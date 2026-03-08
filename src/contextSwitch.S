# Context switch: saves old sp/ra, loads new sp/ra
# void Thread::contextSwitch(Context* old, Context* running)

.global _ZN6Thread13contextSwitchEPNS_7ContextES1_
.type _ZN6Thread13contextSwitchEPNS_7ContextES1_, @function

_ZN6Thread13contextSwitchEPNS_7ContextES1_:
    sd sp, 0*8(a0)
    sd ra, 1*8(a0)

    ld sp, 0*8(a1)
    ld ra, 1*8(a1)

    ret
