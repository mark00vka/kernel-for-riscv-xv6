#ifndef _THREAD_H
#define _THREAD_H

#include "../lib/hw.h"
#include "../h/syscall_c.h"

class Scheduler;

class _thread {
public:
    static thread_t running;
    static time_t time;

    _thread(thread_body_t start_routine, void* arg, void* stack_space);
    _thread(); // for main thread
    ~_thread();

    bool finished = false;
    bool waiting = false;
    bool interrupted = false;

    static thread_t createMain();
    void sync();

    static int exit();
    static void dispatch();
    static void pair(_thread* t1, _thread* t2);
private:
    thread_body_t start_routine = nullptr;
    void* arg = nullptr;
    void* stack = nullptr;
    _thread *twin;
    int synced;

    struct Context {
        uint64 sp;
        uint64 ra;
    };
    Context context = {0, 0};

    static void wrapper();

    static void contextSwitch(Context* oldContext, Context* runningContext);
};

#endif
