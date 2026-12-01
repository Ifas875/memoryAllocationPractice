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
}


void myFree(blockHeader *target){
  blockHeader *subject = start;
  while(subject != nullptr){
    break;
  }
} 


int main(){
  start = reinterpret_cast<blockHeader *>(heap);
  start->empty = true;
  start->size = sizeof(heap) - sizeof(blockHeader);
  start->next = nullptr;
  start->previous = nullptr;

  std::cout << sizeof(*start) << " " << alignof(*start) << std::endl;
  
  return 0;
} 