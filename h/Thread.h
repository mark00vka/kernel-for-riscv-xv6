#ifndef _THREAD_H
#define _THREAD_H

#include "../lib/hw.h"
#include "../h/syscall_c.h"

class Scheduler;

class Thread {
public:
    static thread_t running;
    static time_t time;

    Thread(thread_body_t start_routine, void* arg, void* stack_space);
    Thread(); // for main thread
    ~Thread();

    bool finished = false;
    bool waiting = false;
    bool interrupted = false;

    static thread_t createMain();

    static int exit();
    static void dispatch();

private:
    thread_body_t start_routine = nullptr;
    void* arg = nullptr;
    void* stack = nullptr;

    struct Context {
        uint64 sp;
        uint64 ra;
    };
    Context context = {0, 0};

    static void wrapper();

    static void contextSwitch(Context* oldContext, Context* runningContext);
};

#endif
