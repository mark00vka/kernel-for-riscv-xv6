//
// Created by markovka on 3/17/26.
//

#ifndef _BARRIER_H
#define _BARRIER_H
#include "syscall_cpp.h"


class _barrier {
public:
    _barrier(int open=1);
    ~_barrier();
    void open();
    void close();
    void pass();

private:
    _thread* owner;
    int is_open = 0, is_owner_blocked = 0;
};


#endif