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


blockHeader * myMalloc(size_t required){
  size_t requiredSize = (required + 7) & ~7;
  //Start from the beginning and loop forwards
  blockHeader *subject = start;

  while(subject){
    if(subject->empty){
      if(subject->size >= requiredSize){
        
      }
    }
    subject = subject->next;
  }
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