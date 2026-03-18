#ifndef _SYSCALL_CPP_H
#define _SYSCALL_CPP_H

#include "syscall_c.h"

class Semaphore;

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

    static void SetMaximumThreads (int num_of_threads);

protected:
    Thread ();
    virtual void run () {}

private:
    thread_t myHandle;
    thread_body_t body;
    void* arg;
    static int maxThreads;
    static Semaphore *maxThreadsSem;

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

class Console {
public:
    static char getc ();
    static void putc (char);
};

#endif