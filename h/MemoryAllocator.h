#ifndef _MEMORY_ALLOCATOR_H
#define _MEMORY_ALLOCATOR_H

#include "../lib/hw.h"

class MemoryAllocator {
public:
    static MemoryAllocator& getInstance();

    void* alloc(size_t size);


    int free(void* ptr);
    size_t getFreeSpace();
    size_t getLargestFreeBlock();

private:
    MemoryAllocator();
    MemoryAllocator(const MemoryAllocator&) = delete;
    MemoryAllocator& operator=(const MemoryAllocator&) = delete;

    static bool initialized;

    struct Block {
        size_t size{};
        Block *next{}, *prev{};
        bool isFree = true;
    };

    Block* head;

    void *allocFromBlock(Block *block, size_t size);

    size_t align(size_t addr);

    void coalesce(Block* prev, Block* curr);
};

#endif
