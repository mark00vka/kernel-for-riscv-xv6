#include "../h/MemoryAllocator.h"

bool MemoryAllocator::initialized = false;

MemoryAllocator &MemoryAllocator::getInstance() {
    static MemoryAllocator instance;
    return instance;
}

MemoryAllocator::MemoryAllocator() {
    if (initialized) return;
    initialized = true;

    // align start UP, end DOWN to MEM_BLOCK_SIZE boundary
    size_t memStart = align((size_t) HEAP_START_ADDR + MEM_BLOCK_SIZE - 1);
    size_t memEnd = align((size_t) HEAP_END_ADDR);

    head = (Block*) memStart;
    head->size = memEnd - memStart;  // bytes
    head->next = nullptr;
    head->prev = nullptr;
    head->isFree = true;
}

void * MemoryAllocator::alloc(size_t size) {
    size = (size + 1) * MEM_BLOCK_SIZE;

    Block* curr = head;
    while (curr) {
        if (curr->size >= size)
            return allocFromBlock(curr, size);

        curr = curr->next;
    }

    return nullptr;
}

void * MemoryAllocator::allocFromBlock(Block* block, size_t size) {
    if (block->size - size >= MEM_BLOCK_SIZE) {
        // enough leftover to split

        Block *leftoverBlock = (Block*) ((size_t) block + size);
        leftoverBlock->size = block->size - size;
        leftoverBlock->next = block->next;
        leftoverBlock->prev = block->prev;
        leftoverBlock->isFree = true;

        if (block->prev) block->prev->next = leftoverBlock;
        else head = leftoverBlock;
        if (block->next) block->next->prev = leftoverBlock;

    } else {
        // use the whole block, remove from free list

        if (block->prev) block->prev->next = block->next;
        else head = block->next;
        if (block->next) block->next->prev = block->prev;
    }

    block->size = size;
    block->isFree = false;
    return (void*) ((size_t) block + MEM_BLOCK_SIZE);
}

int MemoryAllocator::free(void *ptr) {
    if (ptr < HEAP_START_ADDR || ptr >= HEAP_END_ADDR) return -1;

    Block* freed = (Block*) ((size_t) ptr - MEM_BLOCK_SIZE);

    if (freed->isFree) return -1;

    freed->isFree = true;

    Block* prev = nullptr;
    Block* curr = head;

    while (curr && curr < freed) {
        prev = curr;
        curr = curr->next;
    }

    if (curr == freed) return -1;

    freed->next = curr;
    freed->prev = prev;

    if (prev) prev->next = freed;
    else head = freed;
    if (curr) curr->prev = freed;

    // coalesce with neighbors
    if (curr) coalesce(freed, curr);
    if (prev) coalesce(prev, freed);

    return 0;
}

size_t MemoryAllocator::getFreeSpace() {
    Block* curr = head;
    size_t total = 0;

    while (curr) {
        total += curr->size - MEM_BLOCK_SIZE;  // subtract header from each free block
        curr = curr->next;
    }

    return total;
}

size_t MemoryAllocator::getLargestFreeBlock() {
    Block* curr = head;
    size_t largest = 0;

    while (curr) {
        if (curr->size > largest) largest = curr->size;
        curr = curr->next;
    }

    return largest - MEM_BLOCK_SIZE;
}

void MemoryAllocator::coalesce(Block *prev, Block *curr) {
    if (!prev->isFree || !curr->isFree) return;
    if ((size_t) prev + prev->size != (size_t) curr) return;

    prev->size += curr->size;
    prev->next = curr->next;
    if (curr->next) curr->next->prev = prev;
}

size_t MemoryAllocator::align(const size_t addr) {
    return addr / MEM_BLOCK_SIZE * MEM_BLOCK_SIZE;
}
