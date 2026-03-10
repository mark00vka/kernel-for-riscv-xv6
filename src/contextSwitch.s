# 0 "src/contextSwitch.S"
# 0 "<built-in>"
# 0 "<command-line>"
# 1 "/opt/riscv/sysroot/usr/include/stdc-predef.h" 1 3 4
# 0 "<command-line>" 2
# 1 "src/contextSwitch.S"
# Context switch: saves old sp/ra, loads new sp/ra
# void _thread::contextSwitch(Context* old, Context* running)

.global _ZN7_thread13contextSwitchEPNS_7ContextES1_
.type _ZN7_thread13contextSwitchEPNS_7ContextES1_, @function

_ZN7_thread13contextSwitchEPNS_7ContextES1_:
    sd sp, 0*8(a0)
    sd ra, 1*8(a0)

    ld sp, 0*8(a1)
    ld ra, 1*8(a1)

    ret
