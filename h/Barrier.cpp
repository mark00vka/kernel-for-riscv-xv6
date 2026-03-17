#include "Barrier.h"

#include "Scheduler.h"
#include "Thread.h"

_barrier::_barrier(int open) : is_open(open) {
    owner = _thread::running;
}

_barrier::~_barrier() {
    if (is_owner_blocked) {
        owner->waiting = false;
        Scheduler::getInstance().putReady(owner);
    }
}

void _barrier::open() {
    is_open=1;
    if (is_owner_blocked) {
        owner->waiting = false;
        Scheduler::getInstance().putReady(owner);
        is_owner_blocked = 0;
    }
}

void _barrier::close() {
    is_open=0;
}

void _barrier::pass() {
    if (is_open) return;

    _thread* thread = _thread::running;
    if (thread == owner) {
        is_owner_blocked = 1;
        thread->waiting = true;
        thread->dispatch();
    }
}
