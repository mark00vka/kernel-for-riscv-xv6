#include "../h/Thread.h"
#include "../h/Scheduler.h"
#include "../h/MemoryAllocator.h"
#include "../h/riscv.h"

thread_t Thread::running = nullptr;
time_t Thread::time = 0;

Thread::Thread(thread_body_t start_routine, void* arg, void* stack_space)
    : start_routine(start_routine), arg(arg), stack(stack_space)
{
    // stack grows downward
    context.sp = (uint64)stack_space + DEFAULT_STACK_SIZE;
    context.ra = (uint64)wrapper;
    Scheduler::getInstance().putReady(this);
}

Thread::Thread() {
    // main thread — no stack, no routine, context will be filled by contextSwitch
}

Thread::~Thread() {
    if (stack) {
        MemoryAllocator::getInstance().free(stack);
    }
}

thread_t Thread::createMain() {
    thread_t mainThread = new Thread();
    running = mainThread;
    return mainThread;
}

void Thread::wrapper() {
    Riscv::popSppSpie();
    running->start_routine(running->arg);
    thread_exit();
}

int Thread::exit() {
    if (!running) return -1;
    running->finished = true;
    dispatch();
    return 0;
}

void Thread::dispatch() {
    thread_t old = running;
    if (!old->finished && !old->waiting) {
        Scheduler::getInstance().putReady(old);
    }
    running = Scheduler::getInstance().getReady();
    contextSwitch(&old->context, &running->context);
}
