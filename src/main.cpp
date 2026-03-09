#include "../lib/hw.h"
#include "../h/riscv.h"
#include "../h/Thread.h"

extern void userMain();

void main() {
    // set trap handler
    Riscv::w_stvec((uint64)&Riscv::supervisorTrap);

    // create main thread (uses current kernel stack)
    _thread::createMain();

    // enable interrupts
    Riscv::ms_sstatus(Riscv::SSTATUS_SIE);

    userMain();

    // disable interrupts before exiting
    Riscv::mc_sstatus(Riscv::SSTATUS_SIE);
}
