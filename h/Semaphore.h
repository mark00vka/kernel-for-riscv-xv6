//
// Created by markovka on 3/9/26.
//

#ifndef _SEMAPHORE_H
#define _SEMAPHORE_H
#include "Thread.h"

class Semaphore {
public:
    Semaphore(unsigned init = 1);
    ~Semaphore();

    int wait();
    int signal();

private:
    int value;
    struct BlockedThread {
        Thread* thread;
        BlockedThread* next;
        BlockedThread(Thread* t) : thread(t), next(nullptr) {}
    };
    BlockedThread *blockedHead = nullptr, *blockedTail = nullptr;
};


#endif
