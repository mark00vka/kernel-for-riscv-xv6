#include "../h/syscall_cpp.h"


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

Thread::Thread(thread_body_t body, void *arg) {
    this->body = body;
    this->arg = arg;
}

Thread::Thread() {
    this->body = runWrapper;
    this->arg = this;
}

Thread::~Thread() {}

void Thread::runWrapper(void* arg) {
    Thread* t = (Thread*) arg;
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

void Thread::sync() {
    thread_sync(myHandle);
}

void Thread::pair(Thread *t1, Thread *t2) {
    thread_pair(t1->myHandle, t2->myHandle);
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

char Console::getc() {
    return ::getc();
}

void Console::putc(char c) {
    ::putc(c);
}