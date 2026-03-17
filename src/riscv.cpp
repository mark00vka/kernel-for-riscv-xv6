#include "../h/riscv.h"
#include "../h/syscall_c.h"
#include "../h/MemoryAllocator.h"
#include "../h/Thread.h"
#include "../h/Scheduler.h"
#include "../h/Semaphore.h"
#include "../h/Console.h"
#include "../test/printing.hpp"

void Riscv::popSppSpie() {
    __asm__ volatile("csrw sepc, ra");
    __asm__ volatile("sret");
}

void Riscv::handleSupervisorTrap() {
    volatile uint64 scause = r_scause();
    volatile uint64 sepc = r_sepc();
    volatile uint64 sstatus = r_sstatus();



    if (scause == USER_ECALL || scause == SYSTEM_ECALL) {
        uint64 code = r_user_reg(A0);
        sepc += 4; // skip past ecall instruction

        switch (code) {
            case MEM_ALLOC: {
                size_t blockSize = r_user_reg(A1);
                void* addr = MemoryAllocator::getInstance().alloc(blockSize);
                w_user_reg(A0, (uint64)addr);
                break;
            }
            case MEM_FREE: {
                uint64 addr = r_user_reg(A1);
                int ret = MemoryAllocator::getInstance().free((void*)addr);
                w_user_reg(A0, (uint64)ret);
                break;
            }
            case MEM_GET_FREE_SPACE: {
                size_t size = MemoryAllocator::getInstance().getFreeSpace();
                w_user_reg(A0, size);
                break;
            }
            case MEM_GET_LARGEST_FREE_BLOCK: {
                size_t size = MemoryAllocator::getInstance().getLargestFreeBlock();
                w_user_reg(A0, size);
                break;
            }
            case THREAD_CREATE: {
                uint64 handle = r_user_reg(A1);
                uint64 start_routine = r_user_reg(A2);
                uint64 arg = r_user_reg(A3);
                uint64 stack_space = r_user_reg(A4);

                if ((thread_t*)handle == nullptr || (thread_body_t)start_routine == nullptr || (void*)stack_space == nullptr) {
                    w_user_reg(A0, -1);
                } else {
                    thread_t thread = new _thread((thread_body_t)start_routine, (void*)arg, (void*)stack_space);
                    *(thread_t*)handle = thread;
                    w_user_reg(A0, 0);
                }
                break;
            }
            case THREAD_EXIT: {
                int ret = _thread::exit();
                w_user_reg(A0, ret);
                break;
            }
            case THREAD_DISPATCH: {
                _thread::dispatch();
                break;
            }
            case THREAD_PAIR: {
                uint64 t1 = r_user_reg(A1);
                uint64 t2 = r_user_reg(A2);
                if ((thread_t)t1 == nullptr || (thread_t)t2 == nullptr) {
                    w_user_reg(A0, -1);
                } else {
                    _thread::pair((thread_t)t1, (thread_t)t2);
                    w_user_reg(A0, 0);
                }
                break;
            }
            case THREAD_SYNC: {
                uint64 handle = r_user_reg(A1);
                if ((thread_t)handle == nullptr) {
                    w_user_reg(A0, -1);
                } else {
                    ((thread_t)handle)->sync();
                    w_user_reg(A0, 0);
                }
                break;
            }
            case SEM_OPEN: {
                uint64 handle = r_user_reg(A1);
                uint64 init = r_user_reg(A2);

                if ((sem_t*)handle == nullptr) {
                    w_user_reg(A0, -1);
                } else {
                    sem_t sem = new _semaphore((unsigned)init);
                    *(sem_t*)handle = sem;
                    w_user_reg(A0, 0);
                }
                break;
            }
            case SEM_CLOSE: {
                uint64 handle = r_user_reg(A1);
                if ((sem_t)handle == nullptr) {
                    w_user_reg(A0, -1);
                } else {
                    delete (sem_t)handle;
                    w_user_reg(A0, 0);
                }
                break;
            }
            case SEM_WAIT: {
                uint64 handle = r_user_reg(A1);
                if ((sem_t)handle == nullptr) {
                    w_user_reg(A0, -1);
                } else {
                    int ret = ((sem_t)handle)->wait();
                    w_user_reg(A0, ret);
                }
                break;
            }
            case SEM_SIGNAL: {
                uint64 handle = r_user_reg(A1);
                if ((sem_t)handle == nullptr) {
                    w_user_reg(A0, -1);
                } else {
                    int ret = ((sem_t)handle)->signal();
                    w_user_reg(A0, ret);
                }
                break;
            }
            case TIME_SLEEP: {
                uint64 period = r_user_reg(A1);
                Scheduler::getInstance().putSleeping(_thread::running, period);
                _thread::dispatch();
                w_user_reg(A0, 0);
                break;
            }
            case GETC: {
                char c = _console::getInstance().getc();
                w_user_reg(A0, c);
                break;
            }
            case PUTC: {
                char c = r_user_reg(A1);
                _console::getInstance().putc(c);
                break;
            }
        }
    }
    else if (scause == TIMER_INTERRUPT) {
        mc_sip(SIP_SSIE);
        _thread::time++;
        Scheduler::getInstance().updateSleeping();
        if (_thread::time >= DEFAULT_TIME_SLICE) {
            _thread::time = 0;
            _thread::dispatch();
        }
    }
    else if (scause == CONSOLE_INTERRUPT) {
        int irq = plic_claim();
        if (irq == (int)CONSOLE_IRQ) {
            _console::getInstance().handler();
            plic_complete(irq);
        }
    }
    else {
        // unknown trap
        uint32 val = 0x5555;
        uint64 addr = 0x100000;
        __asm__ volatile("sw %[val], 0(%[addr])" : : [val] "r"(val), [addr] "r"(addr));
    }

    w_sepc(sepc);
    w_sstatus(sstatus);
}
