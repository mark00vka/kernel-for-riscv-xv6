
#include "../lib/hw.h"
#include "../lib/console.h"
#include "../h/syscall_c.h"
#include "../h/Thread.h"

void printStr(const char* s) {
    while (*s) __putc(*s++);
}

semaphore_t sem;

void threadA(void* arg) {
    for (int i = 0; i < 5; i++) {
        printStr("A waiting\n");
        sem_wait(sem);
        printStr("A got signal\n");
    }
}

void threadB(void* arg) {
    for (int i = 0; i < 5; i++) {
        printStr("B signaling\n");
        sem_signal(sem);
        thread_dispatch();
    }
}

void userMain() {
    sem_open(&sem, 0);  // starts at 0 — A will block until B signals

    thread_t a, b;
    thread_create(&a, threadA, nullptr);
    thread_create(&b, threadB, nullptr);

    while (!a->finished || !b->finished) {
        thread_dispatch();
    }

    sem_close(sem);
    printStr("DONE\n");
}
