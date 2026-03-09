#include "../h/Scheduler.h"
#include "../h/_thread.h"

Scheduler& Scheduler::getInstance() {
    static Scheduler instance;
    return instance;
}

Scheduler::Scheduler() {}


void Scheduler::putReady(thread_t thread) {
    QueueNode* node = new QueueNode(thread);
    putReady(node);
}

void Scheduler::putReady(QueueNode *node) {
    if (readyTail) {
        readyTail->next = node;
        readyTail = node;
    } else {
        readyHead = readyTail = node;
    }
}

thread_t Scheduler::getReady() {
    if (!readyHead) return nullptr;

    QueueNode* node = readyHead;
    readyHead = readyHead->next;
    if (!readyHead) readyTail = nullptr;

    thread_t thread = node->thread;
    delete node;
    return thread;
}

void Scheduler::putSleeping(thread_t thread, time_t time) {
    thread->waiting = true;

    QueueNode* node = new QueueNode(thread, time, nullptr);
    QueueNode* prev = nullptr;
    QueueNode* curr = sleepingHead;

    // insert into the queue ordered by sleepTime ascending
    while (curr && curr->sleepTime <= node->sleepTime) {
        node->sleepTime -= curr->sleepTime;
        prev = curr;
        curr = curr->next;
    }

    if (prev) prev->next = node;
    else sleepingHead = node;
    node->next = curr;

    if (curr) curr->sleepTime -= node->sleepTime;
}

void Scheduler::updateSleeping() {
    if (!sleepingHead) return;

    if (sleepingHead->sleepTime > 0) {
        sleepingHead->sleepTime--;
    }

    // put every sleepingThread into ready queue when sleepTime <= 0
    while (sleepingHead && sleepingHead->sleepTime <= 0) {
        QueueNode* node = sleepingHead;
        sleepingHead = sleepingHead->next;
        node->thread->waiting = false;
        Scheduler::putReady(node->thread);
        delete node;
    }
}
