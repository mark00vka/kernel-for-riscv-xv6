//
// Created by markovka on 3/9/26.
//

#include "../h/Buffer.h"

Buffer::Buffer(int capacity) : capacity(capacity) {
    buffer = new char[capacity];
    head = tail = 0;
    spaceAvailable = new _semaphore(capacity);
    itemAvailable = new _semaphore(0);
    mutexHead = new _semaphore(1);
    mutexTail = new _semaphore(1);
}

Buffer::~Buffer() {
    delete[] buffer;
    delete spaceAvailable, delete itemAvailable, delete mutexHead, delete mutexTail;
    spaceAvailable = itemAvailable = mutexHead = mutexTail = nullptr;
}

int Buffer::size() {
    int n;
    mutexHead->wait();
    mutexTail->wait();

    if (tail >= head) n = tail - head;
    else n = capacity - (head - tail);

    mutexTail->signal();
    mutexHead->signal();

    return n;
}

void Buffer::put(char c) {
    spaceAvailable->wait();

    mutexTail->wait();
    buffer[tail] = c;
    tail = (tail + 1) % capacity;
    mutexTail->signal();

    itemAvailable->signal();
}

char Buffer::get() {
    itemAvailable->wait();

    mutexHead->wait();
    char c = buffer[head];
    head = (head + 1) % capacity;
    mutexHead->signal();

    spaceAvailable->signal();
    return c;
}
