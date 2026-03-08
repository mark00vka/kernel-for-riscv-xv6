#include "../h/Thread.h"
#include "../lib/hw.h"
#include "../lib/console.h"
#include "../h/syscall_c.h"

void print(const char* s) {
    while (*s) __putc(*s++);
}

void threadA(void* arg) {
    for (int i = 0; i < 5; i++) {
        print("A");
        thread_dispatch();
    }
}

void threadB(void* arg) {
    for (int i = 0; i < 5; i++) {
        print("B");
        thread_dispatch();
    }
}

void userMain() {
    thread_t a, b;
    thread_create(&a, threadA, nullptr);
    thread_create(&b, threadB, nullptr);

    // main thread dispatches to let A and B run
    while (!a->finished || !b->finished) {
        thread_dispatch();
    }

    print("\nDONE\n");
}
