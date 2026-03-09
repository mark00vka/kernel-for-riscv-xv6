//
// Created by markovka on 3/9/26.
//

#include "../h/Semaphore.h"
#include "../h/Scheduler.h"

Semaphore::Semaphore(unsigned init)  : value(init) {}

Semaphore::~Semaphore() {
    while (blockedHead) {
        thread_t thread = blockedHead->thread;
        thread->interrupted = true;
        thread->waiting = false;
        Scheduler::getInstance().putReady(thread);

        BlockedThread *next = blockedHead->next;
        delete blockedHead;
        blockedHead = next;
    }
}

int Semaphore::wait() {
    if (--value < 0) {
        thread_t thread = Thread::running;
        thread->waiting = true;

        BlockedThread *blockedThread = new BlockedThread(thread);
        if (blockedHead) {
            blockedTail->next = blockedThread;
            blockedTail = blockedThread;
        } else {
            blockedHead = blockedTail = blockedThread;
        }

        thread->dispatch();
    }

    if (Thread::running->interrupted) return -1;
    return 0;
}

int Semaphore::signal() {
    if (value++ < 0) {
        thread_t thread = blockedHead->thread;
        thread->waiting = false;
        Scheduler::getInstance().putReady(thread);

        BlockedThread *next = blockedHead->next;
        delete blockedHead;
        blockedHead = next;
    }
    return 0;
}
