#ifndef _BUFFER_H
#define _BUFFER_H
#include "Semaphore.h"


class Buffer {
public:
    Buffer(int capacity = 1024);
    ~Buffer();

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