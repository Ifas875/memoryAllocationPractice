#include <iostream>
#include <string>
#include <stdint.h>


struct blockHeader{
  blockHeader *previous = nullptr;
  blockHeader *next = nullptr;
  size_t size;
  bool empty = false;
};

alignas(blockHeader)  u_int8_t heap[500];
blockHeader *start = nullptr;


size_t align8(size_t n) {
  return (n + 7) & ~static_cast<size_t>(7);
}


void* myMalloc(size_t required) {
  // edge cases first
  if (required == 0) {
    return nullptr;
  }

  //simple loop to find a big enough block
  size_t aligned_size = align8(required);
  size_t MIN_PAYLOAD = 8;
  blockHeader* subject = start;

  while (subject != nullptr) {
    if (subject->empty && subject->size >= aligned_size) {
      size_t leftover = subject->size - aligned_size;

      if (leftover >= sizeof(blockHeader) + MIN_PAYLOAD) {
        uint8_t* raw_addr = reinterpret_cast<uint8_t*>(subject) + sizeof(blockHeader) + aligned_size;
        blockHeader* new_block = reinterpret_cast<blockHeader*>(raw_addr);

        new_block->empty = true;
        new_block->size = leftover - sizeof(blockHeader);
        new_block->next = subject->next;
        new_block->previous = subject;

        if (subject->next != nullptr) {
            subject->next->previous = new_block;
        }
        subject->next = new_block;
        subject->size = aligned_size;
      }

      subject->empty = false;
      return reinterpret_cast<void*>(subject + 1);
    }
    subject = subject->next;
  }
  //
  return nullptr;
}

void myFree(void* ptr) {
  if (ptr == nullptr) {
      return;
  }

  blockHeader* target = reinterpret_cast<blockHeader*>(ptr) - 1;
  target->empty = true;

  if (target->next != nullptr && target->next->empty) {
    blockHeader* next_block = target->next;
    target->size += sizeof(blockHeader) + next_block->size;
    target->next = next_block->next;

    if (next_block->next != nullptr) {
        next_block->next->previous = target;
    }
  }

  if (target->previous != nullptr && target->previous->empty) {
    blockHeader* prev_block = target->previous;
    prev_block->size += sizeof(blockHeader) + target->size;
    prev_block->next = target->next;

    if (target->next != nullptr) {
        target->next->previous = prev_block;
    }
  }
}


void printHeapState() {
  blockHeader* curr = start;
  int index = 0;
  std::cout << "--- Heap State ---\n";
  while (curr != nullptr) {
      std::cout << "Block " << index++
                << " | Addr: " << curr
                << " | Size: " << curr->size
                << " | Free: " << (curr->empty ? "Yes" : "No") << "\n";
      curr = curr->next;
  }
  std::cout << "------------------\n\n";
}


int main(){
  start = reinterpret_cast<blockHeader *>(heap);
  start->empty = true;
  start->size = sizeof(heap) - sizeof(blockHeader);
  start->next = nullptr;
  start->previous = nullptr;

  std::cout << sizeof(*start) << " " << alignof(*start) << std::endl;
  
  int* a = static_cast<int*>(myMalloc(10));       // Rounds up to 16 bytes
  double* b = static_cast<double*>(myMalloc(24)); // Already 24 bytes
  char* c = static_cast<char*>(myMalloc(5));
  printHeapState();

  // Test freeing & coalescing
  myFree(b); // Frees middle block
  myFree(a); // Frees first block -> merges with middle block
  printHeapState();

  myFree(c); // Frees last block -> merges everything back into one 468-byte block
  printHeapState(); 

  return 0;
}    