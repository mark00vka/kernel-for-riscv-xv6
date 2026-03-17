#include "../h/syscall_c.h"

void* mem_alloc(size_t size) {
    size_t blockSize = (size + MEM_BLOCK_SIZE - 1) / MEM_BLOCK_SIZE;
    __asm__ volatile("mv a1, %0" : : "r"(blockSize));
    __asm__ volatile("mv a0, %0" : : "r"(MEM_ALLOC));
    __asm__ volatile("ecall");

    uint64 addr;
    __asm__ volatile("mv %0, a0" : "=r"(addr));
    return (void*)addr;
}

int mem_free(void* ptr) {
    __asm__ volatile("mv a1, %0" : : "r"(ptr));
    __asm__ volatile("mv a0, %0" : : "r"(MEM_FREE));
    __asm__ volatile("ecall");

    uint64 ret;
    __asm__ volatile("mv %0, a0" : "=r"(ret));
    return (int)ret;
}

size_t mem_get_free_space() {
    __asm__ volatile("mv a0, %0" : : "r"(MEM_GET_FREE_SPACE));
    __asm__ volatile("ecall");

    uint64 size;
    __asm__ volatile("mv %0, a0" : "=r"(size));
    return (size_t)size;
}

size_t mem_get_largest_free_block() {
    __asm__ volatile("mv a0, %0" : : "r"(MEM_GET_LARGEST_FREE_BLOCK));
    __asm__ volatile("ecall");

    uint64 size;
    __asm__ volatile("mv %0, a0" : "=r"(size));
    return (size_t)size;
}

int thread_create(thread_t* handle, thread_body_t start_routine, void* arg) {
    void* stack_space = mem_alloc(DEFAULT_STACK_SIZE * MEM_BLOCK_SIZE);
    __asm__ volatile("mv a4, %0" : : "r"(stack_space));
    __asm__ volatile("mv a3, %0" : : "r"(arg));
    __asm__ volatile("mv a2, %0" : : "r"(start_routine));
    __asm__ volatile("mv a1, %0" : : "r"(handle));
    __asm__ volatile("mv a0, %0" : : "r"(THREAD_CREATE));
    __asm__ volatile("ecall");

    uint64 ret;
    __asm__ volatile("mv %0, a0" : "=r"(ret));
    return (int)ret;
}

int thread_exit() {
    __asm__ volatile("mv a0, %0" : : "r"(THREAD_EXIT));
    __asm__ volatile("ecall");

    uint64 ret;
    __asm__ volatile("mv %0, a0" : "=r"(ret));
    return (int)ret;
}

void thread_dispatch() {
    __asm__ volatile("mv a0, %0" : : "r"(THREAD_DISPATCH));
    __asm__ volatile("ecall");
}

void thread_pair(thread_t t1, thread_t t2) {
    __asm__ volatile("mv a2, %0" : : "r"(t1));
    __asm__ volatile("mv a1, %0" : : "r"(t2));
    __asm__ volatile("mv a0, %0" : : "r"(THREAD_PAIR));
    __asm__ volatile("ecall");
}

void thread_sync(thread_t handle) {
    __asm__ volatile("mv a1, %0" : : "r"(handle));
    __asm__ volatile("mv a0, %0" : : "r"(THREAD_SYNC));
    __asm__ volatile("ecall");
}

int sem_open(sem_t* handle, unsigned init) {
    __asm__ volatile("mv a2, %0" : : "r"(init));
    __asm__ volatile("mv a1, %0" : : "r"(handle));
    __asm__ volatile("mv a0, %0" : : "r"(SEM_OPEN));
    __asm__ volatile("ecall");

    uint64 ret;
    __asm__ volatile("mv %0, a0" : "=r"(ret));
    return (int)ret;
}

int sem_close(sem_t handle) {
    __asm__ volatile("mv a1, %0" : : "r"(handle));
    __asm__ volatile("mv a0, %0" : : "r"(SEM_CLOSE));
    __asm__ volatile("ecall");

    uint64 ret;
    __asm__ volatile("mv %0, a0" : "=r"(ret));
    return (int)ret;
}

int sem_wait(sem_t id) {
    __asm__ volatile("mv a1, %0" : : "r"(id));
    __asm__ volatile("mv a0, %0" : : "r"(SEM_WAIT));
    __asm__ volatile("ecall");

    uint64 ret;
    __asm__ volatile("mv %0, a0" : "=r"(ret));
    return (int)ret;
}

int sem_signal(sem_t id) {
    __asm__ volatile("mv a1, %0" : : "r"(id));
    __asm__ volatile("mv a0, %0" : : "r"(SEM_SIGNAL));
    __asm__ volatile("ecall");

    uint64 ret;
    __asm__ volatile("mv %0, a0" : "=r"(ret));
    return (int)ret;
}

int time_sleep(time_t period) {
    __asm__ volatile("mv a1, %0" : : "r"(period));
    __asm__ volatile("mv a0, %0" : : "r"(TIME_SLEEP));
    __asm__ volatile("ecall");

    uint64 ret;
    __asm__ volatile("mv %0, a0" : "=r"(ret));
    return (int)ret;
}

char getc() {
    __asm__ volatile("mv a0, %0" : : "r"(GETC));
    __asm__ volatile("ecall");

    uint64 c;
    __asm__ volatile("mv %0, a0" : "=r"(c));
    return (char)c;
}

void putc(char c) {
    __asm__ volatile("mv a1, %0" : : "r"(c));
    __asm__ volatile("mv a0, %0" : : "r"(PUTC));
    __asm__ volatile("ecall");
}
