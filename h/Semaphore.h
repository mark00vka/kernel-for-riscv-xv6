//
// Created by markovka on 3/9/26.
//

#ifndef _SEMAPHORE_H
#define _SEMAPHORE_H
#include "Thread.h"

class _semaphore {
public:
    _semaphore(unsigned init = 1);
    ~_semaphore();

    int wait();
    int signal();

private:
    int value;
    struct BlockedThread {
        _thread* thread;
        BlockedThread* next;
        BlockedThread(_thread* t) : thread(t), next(nullptr) {}
    };
    BlockedThread *blockedHead = nullptr, *blockedTail = nullptr;
};


#endif
