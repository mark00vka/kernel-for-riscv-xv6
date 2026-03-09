#ifndef _SCHEDULER_H
#define _SCHEDULER_H

#include "../h/syscall_c.h"

class Scheduler {
public:
    static Scheduler& getInstance();

    void putReady(thread_t thread);
    thread_t getReady();

    void putSleeping(thread_t thread, time_t time);
    void updateSleeping();

private:
    Scheduler();
    Scheduler(Scheduler&) = delete;
    Scheduler& operator=(Scheduler&) = delete;

    struct QueueNode {
        thread_t thread;
        time_t sleepTime;
        QueueNode* next;

        QueueNode(thread_t thread) : thread(thread), sleepTime(0), next(nullptr) {}
        QueueNode(thread_t thread, QueueNode* next) : thread(thread), sleepTime(0), next(next) {}
        QueueNode(thread_t thread, time_t sleepTime, QueueNode* next) : thread(thread), sleepTime(sleepTime), next(next) {}
    };

    QueueNode* readyHead = nullptr;
    QueueNode* readyTail = nullptr;
    QueueNode* sleepingHead = nullptr;

    void putReady(QueueNode* node);
};

#endif
