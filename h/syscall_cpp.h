#ifndef _SYSCALL_CPP_H
#define _SYSCALL_CPP_H

#include "syscall_c.h"
#include "../test/printing.hpp"

class Semaphore;
class IntervalThread;

void* operator new (size_t);
void operator delete (void* ptr);

class Thread {
public:
    Thread (void (*body)(void*), void* arg);
    virtual ~Thread ();

    int start ();
    static void dispatch ();
    static int sleep (time_t);
    int getThreadId();

    static void SetMaximumThreads (int num_of_threads, int max_time, int interval_time);

    Semaphore* startSemaphore;
protected:
    static int maxThreads, maxTime, intervalTime;
    static IntervalThread* intervalThread;

    Thread ();
    virtual void run () {}

private:
    thread_t myHandle;
    thread_body_t body;
    void* arg;

    static void runWrapper(void* arg);

};

class Semaphore {
public:
    Semaphore (unsigned init = 1);
    virtual ~Semaphore ();

    int wait ();
    int signal ();

private:
    sem_t myHandle;
};

class PeriodicThread : public Thread {
public:
    ~PeriodicThread();
    void terminate ();

protected:
    PeriodicThread (time_t period);
    virtual void periodicActivation () {}
    virtual void run() override;

private:
    time_t period;
    bool running = true;
};


class IntervalThread : public PeriodicThread {
public:
    explicit IntervalThread (time_t interval) : PeriodicThread(interval), head(nullptr), tail(nullptr) {}
    ~IntervalThread() override;

    void addThread (Thread* thread) {
        if (head == nullptr) {
            head = tail = new WaitingThread(thread);
        } else {
            WaitingThread* temp = new WaitingThread(thread);
            tail->next = temp;
            tail = temp;
        }
    }
protected:
    struct WaitingThread {
        Thread* thread;
        WaitingThread* next;
        explicit WaitingThread (Thread* t) : thread(t), next(nullptr) {}
    };

    WaitingThread* head, * tail;

    void run() override {
        sleep(maxTime);
        printString("Waiting done: \n");
        PeriodicThread::run();
    }

    void periodicActivation () override {
        if (head) {
            head->thread->startSemaphore->signal();
            printString("Interval time elapsed\n");
            WaitingThread* temp = head;
            head = head->next;
            delete temp;
        }
    }
};

class Console {
public:
    static char getc ();
    static void putc (char);
};

#endif