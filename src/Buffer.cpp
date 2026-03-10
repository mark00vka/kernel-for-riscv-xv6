//
// Created by markovka on 3/9/26.
//

#include "../h/Buffer.h"

_buffer::_buffer(int capacity) : capacity(capacity) {
    buffer = new char[capacity];
    head = tail = 0;
    spaceAvailable = new _semaphore(capacity);
    itemAvailable = new _semaphore(0);
    mutexHead = new _semaphore(1);
    mutexTail = new _semaphore(1);
}

_buffer::~_buffer() {
    delete[] buffer;
    delete spaceAvailable, delete itemAvailable, delete mutexHead, delete mutexTail;
    spaceAvailable = itemAvailable = mutexHead = mutexTail = nullptr;
}

int _buffer::size() {
    int n;
    mutexHead->wait();
    mutexTail->wait();

    if (tail >= head) n = tail - head;
    else n = capacity - (head - tail);

    mutexTail->signal();
    mutexHead->signal();

    return n;
}

void _buffer::put(char c) {
    spaceAvailable->wait();

    mutexTail->wait();
    buffer[tail] = c;
    tail = (tail + 1) % capacity;
    mutexTail->signal();

    itemAvailable->signal();
}

char _buffer::get() {
    itemAvailable->wait();

    mutexHead->wait();
    char c = buffer[head];
    head = (head + 1) % capacity;
    mutexHead->signal();

    spaceAvailable->signal();
    return c;
}
