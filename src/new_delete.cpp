#include "../h/MemoryAllocator.h"

void* operator new(size_t size) {
    size_t blocks = (size + MEM_BLOCK_SIZE - 1) / MEM_BLOCK_SIZE;
    return MemoryAllocator::getInstance().alloc(blocks);
}

void* operator new[](size_t size) {
    size_t blocks = (size + MEM_BLOCK_SIZE - 1) / MEM_BLOCK_SIZE;
    return MemoryAllocator::getInstance().alloc(blocks);
}

void operator delete(void* ptr) noexcept {
    MemoryAllocator::getInstance().free(ptr);
}

void operator delete[](void* ptr) noexcept {
    MemoryAllocator::getInstance().free(ptr);
}