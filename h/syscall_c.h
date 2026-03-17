#ifndef _SYSCALL_C_H
#define _SYSCALL_C_H

#include "../lib/hw.h"

enum syscall_codes {
    MEM_ALLOC = 0x01,
    MEM_FREE = 0x02,
    MEM_GET_FREE_SPACE = 0x03,
    MEM_GET_LARGEST_FREE_BLOCK = 0x04,

    THREAD_CREATE = 0x11,
    THREAD_EXIT = 0x12,
    THREAD_DISPATCH = 0x13,

    SEM_OPEN = 0x21,
    SEM_CLOSE = 0x22,
    SEM_WAIT = 0x23,
    SEM_SIGNAL = 0x24,

    BAR_CREATE = 0x51,
    BAR_OPEN = 0x52,
    BAR_CLOSE = 0x53,
    BAR_PASS = 0x54,

    TIME_SLEEP = 0x31,

    GETC = 0x41,
    PUTC = 0x42,
};

void* mem_alloc(size_t size);
int mem_free(void* ptr);
size_t mem_get_free_space();
size_t mem_get_largest_free_block();

class _thread;
typedef _thread* thread_t;
typedef void (*thread_body_t)(void*);

int thread_create(thread_t* handle, thread_body_t start_routine, void* arg);
int thread_exit();
void thread_dispatch();

class _semaphore;
typedef _semaphore* sem_t;

int sem_open(sem_t* handle, unsigned init);
int sem_close(sem_t handle);
int sem_wait(sem_t id);
int sem_signal(sem_t id);

class _barrier;
typedef _barrier* barrier_t;

int barrier_create(barrier_t* handle, unsigned init);
int bar_open(barrier_t* handle);
int bar_close(barrier_t* handle);
int bar_pass(barrier_t* handle);

typedef unsigned long time_t;
int time_sleep(time_t period);

const int EOF = -1;
char getc();
void putc(char c);

#endif
