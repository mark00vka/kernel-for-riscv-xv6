#include "../h/riscv.h"
#include "../h/syscall_c.h"
#include "../h/MemoryAllocator.h"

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
                break;
            }
            case THREAD_EXIT: {
                break;
            }
            case THREAD_DISPATCH: {
                break;
            }
            case SEM_OPEN: {
                break;
            }
            case SEM_CLOSE: {
                break;
            }
            case SEM_WAIT: {
                break;
            }
            case SEM_SIGNAL: {
                break;
            }
            case TIME_SLEEP: {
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
