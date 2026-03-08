#ifndef _RISCV_H
#define _RISCV_H

#include "../lib/hw.h"

class Riscv {
public:
    static void supervisorTrap();

    static void popSppSpie();

    enum scauses {
        TIMER_INTERRUPT = ((1UL << 63) | 1),
        CONSOLE_INTERRUPT = ((1UL << 63) | 9),
        ILLEGAL_INSTRUCTION = 2,
        ILLEGAL_READ_ADDRESS = 5,
        ILLEGAL_WRITE_ADDRESS = 7,
        USER_ECALL = 8,
        SYSTEM_ECALL = 9,
    };

    enum BitMaskSstatus {
        SSTATUS_SIE  = (1 << 1),
        SSTATUS_SPIE = (1 << 5),
        SSTATUS_SPP  = (1 << 8),
    };

    enum BitMaskSip {
        SIP_SSIE = (1 << 1),
        SIP_STIE = (1 << 5),
        SIP_SEIE = (1 << 9),
    };

    static uint64 r_scause();
    static void   w_scause(uint64 val);

    static uint64 r_sepc();
    static void   w_sepc(uint64 val);

    static uint64 r_stvec();
    static void   w_stvec(uint64 val);

    static uint64 r_stval();
    static void   w_stval(uint64 val);

    static uint64 r_sip();
    static void   w_sip(uint64 val);
    static void   ms_sip(uint64 mask);
    static void   mc_sip(uint64 mask);

    static uint64 r_sstatus();
    static void   w_sstatus(uint64 val);
    static void   ms_sstatus(uint64 mask);
    static void   mc_sstatus(uint64 mask);

    static uint64 r_user_reg(uint64 reg);
    static void   w_user_reg(uint64 reg, uint64 val);

private:
    static void handleSupervisorTrap();
};

enum registers {
    ZERO = 0, RA = 1, SP = 2, GP = 3, TP = 4,
    T0 = 5, T1 = 6, T2 = 7,
    S0 = 8, S1 = 9,
    A0 = 10, A1 = 11, A2 = 12, A3 = 13,
    A4 = 14, A5 = 15, A6 = 16, A7 = 17,
    S2 = 18, S3 = 19, S4 = 20, S5 = 21,
    S6 = 22, S7 = 23, S8 = 24, S9 = 25,
    S10 = 26, S11 = 27,
    T3 = 28, T4 = 29, T5 = 30, T6 = 31,
};

inline uint64 Riscv::r_scause() {
    uint64 volatile val;
    __asm__ volatile("csrr %[val], scause" : [val] "=r"(val));
    return val;
}
inline void Riscv::w_scause(uint64 val) {
    __asm__ volatile("csrw scause, %[val]" : : [val] "r"(val));
}

inline uint64 Riscv::r_sepc() {
    uint64 volatile val;
    __asm__ volatile("csrr %[val], sepc" : [val] "=r"(val));
    return val;
}
inline void Riscv::w_sepc(uint64 val) {
    __asm__ volatile("csrw sepc, %[val]" : : [val] "r"(val));
}

inline uint64 Riscv::r_stvec() {
    uint64 volatile val;
    __asm__ volatile("csrr %[val], stvec" : [val] "=r"(val));
    return val;
}
inline void Riscv::w_stvec(uint64 val) {
    __asm__ volatile("csrw stvec, %[val]" : : [val] "r"(val));
}

inline uint64 Riscv::r_stval() {
    uint64 volatile val;
    __asm__ volatile("csrr %[val], stval" : [val] "=r"(val));
    return val;
}
inline void Riscv::w_stval(uint64 val) {
    __asm__ volatile("csrw stval, %[val]" : : [val] "r"(val));
}

inline uint64 Riscv::r_sip() {
    uint64 volatile val;
    __asm__ volatile("csrr %[val], sip" : [val] "=r"(val));
    return val;
}
inline void Riscv::w_sip(uint64 val) {
    __asm__ volatile("csrw sip, %[val]" : : [val] "r"(val));
}
inline void Riscv::ms_sip(uint64 mask) {
    __asm__ volatile("csrs sip, %[mask]" : : [mask] "r"(mask));
}
inline void Riscv::mc_sip(uint64 mask) {
    __asm__ volatile("csrc sip, %[mask]" : : [mask] "r"(mask));
}

inline uint64 Riscv::r_sstatus() {
    uint64 volatile val;
    __asm__ volatile("csrr %[val], sstatus" : [val] "=r"(val));
    return val;
}
inline void Riscv::w_sstatus(uint64 val) {
    __asm__ volatile("csrw sstatus, %[val]" : : [val] "r"(val));
}
inline void Riscv::ms_sstatus(uint64 mask) {
    __asm__ volatile("csrs sstatus, %[mask]" : : [mask] "r"(mask));
}
inline void Riscv::mc_sstatus(uint64 mask) {
    __asm__ volatile("csrc sstatus, %[mask]" : : [mask] "r"(mask));
}

inline uint64 Riscv::r_user_reg(uint64 reg) {
    uint64 val;
    __asm__ volatile("ld %[val], %[reg]*8(fp)" : [val] "=r"(val) : [reg] "i"(reg));
    return val;
}

inline void Riscv::w_user_reg(uint64 reg, uint64 val) {
    __asm__ volatile("sd %[val], %[reg]*8(fp)" : : [val] "r"(val), [reg] "i"(reg));
}

#endif
