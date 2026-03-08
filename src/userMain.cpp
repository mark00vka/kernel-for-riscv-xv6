#include "../lib/hw.h"
#include "../lib/console.h"
#include "../h/MemoryAllocator.h"

void printStr(const char* s) {
    while (*s) __putc(*s++);
}

void printHex(size_t val) {
    char buf[17];
    buf[16] = 0;
    for (int i = 15; i >= 0; i--) {
        int d = val & 0xF;
        buf[i] = d < 10 ? '0' + d : 'a' + d - 10;
        val >>= 4;
    }
    printStr("0x"); printStr(buf);
}

void userMain() {
    MemoryAllocator& alloc = MemoryAllocator::getInstance();

    printStr("Free space: "); printHex(alloc.getFreeSpace()); printStr("\n");

    void* p1 = alloc.alloc(1);  // 1 block
    void* p2 = alloc.alloc(2);  // 2 blocks
    printStr("p1 = "); printHex((size_t)p1); printStr("\n");
    printStr("p2 = "); printHex((size_t)p2); printStr("\n");

    printStr("Free after alloc: "); printHex(alloc.getFreeSpace()); printStr("\n");

    alloc.free(p1);
    printStr("Free after free(p1): "); printHex(alloc.getFreeSpace()); printStr("\n");

    alloc.free(p2);
    printStr("Free after free(p2): "); printHex(alloc.getFreeSpace()); printStr("\n");

    // test double free
    int ret = alloc.free(p1);
    printStr("Double free returned: "); printHex((size_t)ret); printStr("\n");

    printStr("DONE\n");
}
