#include "../h/riscv.h"
#include "../h/syscall_c.h"
#include "../h/MemoryAllocator.h"
#include "../h/Thread.h"
#include "../h/Scheduler.h"
#include "../h/Semaphore.h"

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
                    thread_t thread = new Thread((thread_body_t)start_routine, (void*)arg, (void*)stack_space);
                    *(thread_t*)handle = thread;
                    w_user_reg(A0, 0);
                }
                break;
            }
            case THREAD_EXIT: {
                int ret = Thread::exit();
                w_user_reg(A0, ret);
                break;
            }
            case THREAD_DISPATCH: {
                Thread::dispatch();
                break;
            }
            case SEM_OPEN: {
                uint64 handle = r_user_reg(A1);
                uint64 init = r_user_reg(A2);

                if ((semaphore_t*)handle == nullptr) {
                    w_user_reg(A0, -1);
                } else {
                    semaphore_t sem = new Semaphore((unsigned)init);
                    *(semaphore_t*)handle = sem;
                    w_user_reg(A0, 0);
                }
                break;
            }
            case SEM_CLOSE: {
                uint64 handle = r_user_reg(A1);
                if ((semaphore_t)handle == nullptr) {
                    w_user_reg(A0, -1);
                } else {
                    delete (semaphore_t)handle;
                    w_user_reg(A0, 0);
                }
                break;
            }
            case SEM_WAIT: {
                uint64 handle = r_user_reg(A1);
                if ((semaphore_t)handle == nullptr) {
                    w_user_reg(A0, -1);
                } else {
                    int ret = ((semaphore_t)handle)->wait();
                    w_user_reg(A0, ret);
                }
                break;
            }
            case SEM_SIGNAL: {
                uint64 handle = r_user_reg(A1);
                if ((semaphore_t)handle == nullptr) {
                    w_user_reg(A0, -1);
                } else {
                    int ret = ((semaphore_t)handle)->signal();
                    w_user_reg(A0, ret);
                }
                break;
            }
            case TIME_SLEEP: {
                uint64 period = r_user_reg(A1);
                Scheduler::getInstance().putSleeping(Thread::running, period);
                Thread::dispatch();
                w_user_reg(A0, 0);
                break;
            }
            case GETC: {
                break;
            }
            case PUTC: {
                break;
            }
        }
    }
    else if (scause == TIMER_INTERRUPT) {
        mc_sip(SIP_SSIE);
        Thread::time++;
        Scheduler::getInstance().updateSleeping();
        if (Thread::time >= DEFAULT_TIME_SLICE) {
            Thread::time = 0;
            Thread::dispatch();
        }
    }
    else if (scause == CONSOLE_INTERRUPT) {
        int irq = plic_claim();
        if (irq == (int)CONSOLE_IRQ) {
            // Console::getInstance().handler();
            plic_complete(irq);
        }
    }
    else {
        // unknown trap — force shutdown via QEMU's FINISHER device
        uint32 val = 0x5555;
        uint64 addr = 0x100000;
        __asm__ volatile("sw %[val], 0(%[addr])" : : [val] "r"(val), [addr] "r"(addr));
    }

    w_sepc(sepc);
    w_sstatus(sstatus);
}
