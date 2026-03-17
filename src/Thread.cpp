#include "../h/Thread.h"
#include "../h/Scheduler.h"
#include "../h/MemoryAllocator.h"
#include "../h/riscv.h"
#include "../test/printing.hpp"

thread_t _thread::running = nullptr;
time_t _thread::time = 0;

_thread::_thread(thread_body_t start_routine, void* arg, void* stack_space)
    : start_routine(start_routine), arg(arg), stack(stack_space), twin(nullptr), synced(0)
{
    // stack grows downward
    context.sp = (uint64)stack_space + DEFAULT_STACK_SIZE;
    context.ra = (uint64)wrapper;
    Scheduler::getInstance().putReady(this);
}

_thread::_thread() : twin(nullptr), synced(false) {
}

_thread::~_thread() {
    if (stack) {
        MemoryAllocator::getInstance().free(stack);
    }
}

thread_t _thread::createMain() {
    thread_t mainThread = new _thread();
    running = mainThread;
    return mainThread;
}

void _thread::wrapper() {
    Riscv::popSppSpie();
    running->start_routine(running->arg);
    thread_exit();
}

int _thread::exit() {
    if (!running) return -1;
    running->finished = true;
    dispatch();
    return 0;
}

void _thread::dispatch() {
    thread_t old = running;
    if (!old->finished && !old->waiting) {
        Scheduler::getInstance().putReady(old);
    }
    running = Scheduler::getInstance().getReady();
    contextSwitch(&old->context, &running->context);
}

void _thread::sync() {
    if (twin == nullptr) return;

    if (twin->synced) {
        twin->waiting = false;
        twin->synced = false;
        Scheduler::getInstance().putReady(twin);
        Scheduler::getInstance().putReady(this);
    } else {
        synced = true;
        waiting = true;
    }
    dispatch();
}

void _thread::pair(_thread *t1, _thread *t2) {
    t1->twin = t2;
    t2->twin = t1;
}
