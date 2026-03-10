# 0 "src/trap.S"
# 0 "<built-in>"
# 0 "<command-line>"
# 1 "/opt/riscv/sysroot/usr/include/stdc-predef.h" 1 3 4
# 0 "<command-line>" 2
# 1 "src/trap.S"
# Trap entry point - saves all 32 registers, calls C++ handler, restores and returns

.extern _ZN5Riscv20handleSupervisorTrapEv

.global _ZN5Riscv14supervisorTrapEv
.type _ZN5Riscv14supervisorTrapEv, @function

_ZN5Riscv14supervisorTrapEv:
    # allocate space for 32 registers on stack
    addi sp, sp, -256

    # save all registers x0-x31
    .irp index, 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31
    sd x\index, \index * 8(sp)
    .endr

    call _ZN5Riscv20handleSupervisorTrapEv

    # restore all registers x0-x31
    .irp index, 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31
    ld x\index, \index * 8(sp)
    .endr

    addi sp, sp, 256

    sret
