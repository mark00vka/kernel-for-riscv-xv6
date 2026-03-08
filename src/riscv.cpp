#include "../h/riscv.h"

void Riscv::handleSupervisorTrap() {
    // TODO: implement trap handling
}

void Riscv::popSppSpie() {
    __asm__ volatile ("csrw sepc, ra");
    __asm__ volatile ("sret");
}
