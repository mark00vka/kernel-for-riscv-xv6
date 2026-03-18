#include "../h/syscall_cpp.h"

#include "../test/printing.hpp"


void* operator new (size_t size) {
    return mem_alloc(size);
}

void* operator new[] (size_t size) {
    return mem_alloc(size);
}

void operator delete (void* ptr) {
    mem_free(ptr);
}

void operator delete[] (void* ptr){
    mem_free(ptr);
}

int Thread::maxThreads = 5, Thread::maxTime = 10, Thread::intervalTime = 10;
IntervalThread* Thread::intervalThread = nullptr;

Thread::Thread(thread_body_t body, void *arg) {
    this->body = body;
    this->arg = arg;
    this->startSemaphore = new Semaphore(0);
}

Thread::Thread() {
    this->body = runWrapper;
    this->arg = this;
    this->startSemaphore = new Semaphore(0);
}

Thread::~Thread() {}

void Thread::runWrapper(void* arg) {
    Thread* t = (Thread*) arg;
    if (maxThreads-- < 0) {
        intervalThread->addThread(t);
        t->startSemaphore->wait();
    }
    t->run();
}

int Thread::start() {
    return thread_create(&myHandle, body, arg);
}

void Thread::dispatch() {
    thread_dispatch();
}

int Thread::sleep(time_t period) {
    return time_sleep(period);
}

int Thread::getThreadId() {
    return thread_getid(this->myHandle);
}

void Thread::SetMaximumThreads(int num_of_threads, int max_time, int interval_time) {
    maxThreads = num_of_threads;
    maxTime = max_time;
    intervalTime = interval_time;
    intervalThread = new IntervalThread(interval_time);
    intervalThread->start();
}

Semaphore::Semaphore(unsigned init) {
    sem_open(&myHandle, init);
}

Semaphore::~Semaphore() {
    sem_close(myHandle);
}

int Semaphore::wait() {
    return sem_wait(myHandle);
}

int Semaphore::signal() {
    return sem_signal(myHandle);
}

PeriodicThread::PeriodicThread(time_t period) : period(period) {}

PeriodicThread::~PeriodicThread() {
    terminate();
}

void PeriodicThread::terminate() {
    running = false;
}

void PeriodicThread::run() {
    while(running) {
        periodicActivation();
        sleep(period);
    }
}

IntervalThread::~IntervalThread() {
    terminate();
    while (head) {
        WaitingThread* temp = head;
        head = head->next;
        delete temp;
    }
}

char Console::getc() {
    return ::getc();
}

void Console::putc(char c) {
    ::putc(c);
}