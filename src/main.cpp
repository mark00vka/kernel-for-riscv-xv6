#include "../h/riscv.h"
#include "../h/syscall_cpp.h"
#include "../h/Thread.h"
#include "../h/Console.h"

extern void userMain();

void idle(void*) {
    while(1) {
        Thread::dispatch();
    }
}

void userMainWrapper(void* arg) {
    Semaphore* sem = (Semaphore*) arg;
    userMain();
    sem->signal();
}

int main() {
    Riscv::w_stvec((uint64) Riscv::supervisorTrap);

    thread_t mainThread = _thread::createMain();
    _thread::running = mainThread;

    Thread* idleThread = new Thread(idle, nullptr);
    idleThread->start();

    Semaphore* userSem = new Semaphore(0);
    Thread* userThread = new Thread(userMainWrapper, userSem);
    userThread->start();

    userSem->wait();
    delete userSem;

    return 0;
}