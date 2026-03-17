#include "../h/Thread.h"
#include "../h/Scheduler.h"
#include "../h/MemoryAllocator.h"
#include "../h/riscv.h"
#include "../h/syscall_cpp.h"

thread_t _thread::running = nullptr;
time_t _thread::time = 0;

_thread::_thread(thread_body_t start_routine, void* arg, void* stack_space)
    : start_routine(start_routine), arg(arg), stack(stack_space)
{
    // stack grows downward
    context.sp = (uint64)stack_space + DEFAULT_STACK_SIZE;
    context.ra = (uint64)wrapper;
    Scheduler::getInstance().putReady(this);
}

_thread::_thread() : parent(nullptr), childCount(0), childrenSem(nullptr) {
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
    } else if (old->finished) {
        if (old->parent) {
            old->parent->childCount--;
            if (old->parent->childCount == 0) {
                old->parent->childrenSem->signal();
            }
        }
    }
    running = Scheduler::getInstance().getReady();
    contextSwitch(&old->context, &running->context);
}

void _thread::add_child(thread_t parent, thread_t child) {
    child->parent = parent;
    parent->childCount++;
    if (parent->childrenSem == nullptr) {
        parent->childrenSem = new Semaphore();
    }
}

void _thread::join_all_children() {
    if (running->childCount <= 0) return;
    running->childrenSem->wait();
}
