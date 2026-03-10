#ifndef _BUFFER_H
#define _BUFFER_H
#include "Semaphore.h"


class _buffer {
public:
    _buffer(int capacity = 1024);
    ~_buffer();

    int getCapacity() { return capacity; }
    int size();

    void put(char c);
    char get();

private:
    int capacity;
    char *buffer;
    int head, tail;

    _semaphore *spaceAvailable, *itemAvailable,
                *mutexHead, *mutexTail;
};


#endif