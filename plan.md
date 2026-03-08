# OS1 Project Plan - 3 Day Schedule

## Project Overview

Build a small RISC-V kernel (C/C++ with assembly) that supports:
- Memory allocator
- Threads (creation, exit, dispatch)
- Semaphores
- Preemptive time sharing (timer interrupt)
- Console I/O (keyboard interrupt)
- Three interface layers: ABI (assembly), C API (`syscall_c`), C++ API (`syscall_cpp`)

**Architecture:** Monolithic kernel, single address space (kernel + user), single processor.
Kernel runs in supervisor mode, user code in user mode. All linked into one binary.

**Grading Breakdown:**
| # | Task | Points |
|---|------|--------|
| 1 | Memory allocation (`mem_alloc`, `mem_free`) | 5 |
| 2 | Threads (`thread_create`, `thread_exit`, `thread_dispatch`) - synchronous only | 10 |
| 3 | Semaphores (`sem_open`, `sem_close`, `sem_wait`, `sem_signal`) | 5 |
| 4 | Async context switch (timer + keyboard interrupts, `time_sleep`, `getc`, `putc`, `PeriodicThread`) | 10 |
| 5 | Bonus: early submission | 10 |

---

## File Structure to Create

```
src/
  MemoryAllocator.cpp
  Thread.cpp
  Scheduler.cpp
  Semaphore.cpp
  Console.cpp
  syscall_c.cpp
  syscall_cpp.cpp
  riscv.cpp          // trap handler + CSR utilities
  main.cpp           // kernel init
  trap.S             // assembly: trap entry/exit (save/restore all regs)
  contextSwitch.S    // assembly: switch SP+RA between threads

h/ (inc/)
  MemoryAllocator.hpp
  Thread.hpp
  Scheduler.hpp
  Semaphore.hpp
  Console.hpp
  syscall_c.hpp      // provided (interface spec)
  syscall_cpp.hpp    // provided (interface spec)
  riscv.hpp
```

---

## Key Design Decisions

1. **Memory Allocator:** Free list with first-fit, coalescing adjacent free blocks on `mem_free`. Each free block stores `{size, next}` header.

2. **Thread Context:** Store only SP and RA (2 registers = 16 bytes). The trap handler saves/restores all 32 registers on the stack. Context switch only swaps SP/RA.

3. **Scheduler:** FIFO ready queue. Sleeping threads in a delta-encoded sorted list (only decrement head each tick).

4. **Kernel Stack:** Kernel code runs on the stack of the current thread (simplest variant). No separate kernel stack.

5. **Mutual Exclusion:** Mask interrupts on entry to trap handler (hardware does this via SIE bit). No spin locks needed (single processor).

6. **Console I/O:** Two buffers (input + output). Internal kernel threads as producer/consumer. Interrupt handler drains HW UART into input buffer and output buffer into HW UART.

7. **Idle Thread:** Always-ready thread that loops calling `dispatch()`. Ensures scheduler always has something to run.

---

## DAY 1: Foundation (Memory + Trap + Thread skeleton)

### Morning: Project setup + MemoryAllocator

- [ ] Set up project directory structure (`src/`, `h/`), verify Makefile works
- [ ] Implement `MemoryAllocator` class (singleton)
  - Free list with `{size_t size; FreeBlock* next}` header
  - `mem_alloc(size)`: round up to `MEM_BLOCK_SIZE`, first-fit search, split block if needed
  - `mem_free(ptr)`: re-insert into sorted free list, coalesce with neighbors
  - `mem_get_free_space()` and `mem_get_largest_free_block()`
  - Heap range: `HEAP_START_ADDR` to `HEAP_END_ADDR` (from `hw.h`)

### Afternoon: Trap infrastructure + ABI layer

- [ ] Implement `riscv.hpp` - static utility class for CSR register access
  - Inline asm wrappers: `r_scause()`, `w_scause()`, `r_sepc()`, `w_sepc()`, `r_sstatus()`, `w_sstatus()`, `r_sip()`, `w_sip()`, `w_stvec()`
  - Bit masks for `sstatus` (SIE, SPIE, SPP) and `sip` (SSIP, SSIE, SEIP, SEIE)
  - Enum for register indices (to read/write saved user regs from trap frame)
- [ ] Write `trap.S` - supervisor trap entry point
  - Save all 32 registers to stack (allocate 256 bytes)
  - Call C++ handler: `Riscv::handleSupervisorTrap()`
  - Restore all 32 registers
  - `sret`
- [ ] Implement basic `handleSupervisorTrap()` in `riscv.cpp`
  - Read `scause` to determine trap type
  - Handle `ecall` from user mode (scause == 8): read syscall code from a0, increment sepc+4
  - Dispatch to `mem_alloc` and `mem_free` handlers
  - For now, halt on unknown traps

### Evening: C API for memory + basic syscall_c

- [ ] Implement `syscall_c.cpp` - just `mem_alloc` and `mem_free` wrappers
  - Pattern: move args to a1..a7, move opcode to a0, `ecall`, read result from a0
  - `mem_alloc`: convert bytes to blocks in C API, call ABI
  - `mem_free`, `mem_get_free_space`, `mem_get_largest_free_block`
- [ ] Write `main.cpp` skeleton
  - Set `stvec` to trap entry
  - Initialize `MemoryAllocator`
  - Call `userMain()`
- [ ] **TEST**: Verify memory allocation works via the provided test programs

**Day 1 deliverable:** Memory allocator working end-to-end through all layers (ABI + C API). Trap handler dispatches `mem_alloc`/`mem_free` syscalls correctly.

---

## DAY 2: Threads + Semaphores (synchronous context switch)

### Morning: Thread + Scheduler + context switch

- [ ] Write `contextSwitch.S`
  - Function `contextSwitch(Context* old, Context* new)`
  - Save `sp` and `ra` to old context, load from new context, `ret`
- [ ] Implement `Thread` class (`_thread` internally)
  - `Context { uint64 sp; uint64 ra; }`
  - Constructor: allocate stack, set initial SP to stack top, set initial RA to wrapper function
  - Static `running` pointer to current thread
  - `wrapper()` function: set SPP to 0 (user mode), set SPIE, `sret` to thread body; after body returns, call `thread_exit()`
  - `dispatch()`: get next from scheduler, call `contextSwitch`
  - `exit()`: mark finished, dispatch next
  - `createMain()`: create thread for existing main execution context
- [ ] Implement `Scheduler` class (singleton)
  - Ready queue (FIFO linked list): `put(thread)`, `get() -> thread`
  - For now, skip sleeping queue (Day 3)
- [ ] Add `thread_create`, `thread_exit`, `thread_dispatch` to trap handler
  - `thread_create` at ABI level takes `(handle, routine, arg, stack_space)`
  - `thread_create` at C API allocates stack via `mem_alloc`, then calls ABI version

### Afternoon: Idle thread + main thread + testing

- [ ] Update `main.cpp`:
  - Create main thread (`_thread::createMain()`)
  - Create idle thread (loops calling `thread_dispatch()`)
  - Create user thread (wraps `userMain()`)
  - Wait for user thread to finish (use semaphore later, for now just dispatch loop)
- [ ] Add `thread_dispatch` to syscall_c
- [ ] **TEST**: Multiple threads running cooperatively (dispatch-only, no preemption yet)

### Evening: Semaphores

- [ ] Implement `Semaphore` class (`_sem` internally)
  - `int val` + blocked thread list
  - `wait()`: val--; if val < 0, block current thread (add to blocked list, dispatch)
  - `signal()`: val++; if val <= 0, unblock one thread (move to ready queue)
  - Destructor: unblock all waiting threads with error status
- [ ] Add semaphore syscalls to trap handler: `sem_open`, `sem_close`, `sem_wait`, `sem_signal`
- [ ] Implement semaphore C API wrappers in `syscall_c.cpp`
- [ ] Use semaphore in `main.cpp` to properly wait for `userMain()` completion
- [ ] **TEST**: Semaphore-based synchronization between threads

**Day 2 deliverable:** Threads + semaphores working with synchronous context switch. Tasks 1-3 complete (20 points).

---

## DAY 3: Async preemption + Console I/O + C++ API

### Morning: Timer interrupt + preemption

- [ ] Add timer interrupt handling to trap handler
  - Detect timer interrupt: `scause == 0x8000000000000001`
  - Clear SSIP bit in `sip`
  - Track time counter (static variable)
  - On each tick: decrement remaining time slice
  - When time slice expires: reset counter, call `dispatch()` (preemptive switch)
- [ ] Add sleeping thread support to Scheduler
  - `putSleeping(thread, time)`: insert into delta-encoded sleeping list
  - `updateSleeping()`: decrement head, wake threads whose time reached 0
- [ ] Implement `time_sleep` syscall (C API + ABI + trap handler)
  - Put current thread into sleeping list, dispatch next
- [ ] **TEST**: Preemptive scheduling works, `time_sleep` works

### Afternoon: Console I/O

- [ ] Implement `Console` class (singleton)
  - Input buffer + output buffer (circular arrays with semaphores or simple bounded buffers)
  - `_putc(char)`: put char in output buffer; if HW ready, send immediately
  - `_getc()`: get char from input buffer (block if empty)
  - `handler()`: called on console interrupt - drain RX into input buffer, drain output buffer into TX
- [ ] Add console interrupt handling to trap handler
  - Detect external interrupt: `scause == 0x8000000000000009`
  - Claim from PLIC (`plic_claim()`), handle if IRQ==10, complete (`plic_complete()`)
- [ ] Add `getc` and `putc` syscalls to trap handler + C API
- [ ] Create internal console output thread (kernel thread that drains output buffer to HW)
- [ ] **TEST**: Console input/output works, keyboard interrupts handled

### Evening: C++ API + final testing

- [ ] Implement `syscall_cpp.cpp`:
  - `operator new` / `operator delete` -> `mem_alloc` / `mem_free`
  - `Thread` class: wraps `thread_create`, `start()`, `dispatch()`, `sleep()`, virtual `run()`
  - `Semaphore` class: wraps `sem_open/close/wait/signal`
  - `PeriodicThread` class: `run()` loops calling `periodicActivation()` + `sleep(period)`
  - `Console` class: static `getc()` / `putc()`
- [ ] Final integration testing with all provided test programs
- [ ] Clean up code, review edge cases:
  - Thread exit when no more threads
  - Semaphore close with blocked threads
  - Memory fragmentation handling
  - Proper SPP/SPIE bit management on context restore
- [ ] **Package and submit**

**Day 3 deliverable:** Full project complete. All 4 tasks done (30 points + potential 10 bonus).

---

## Critical Implementation Notes

### ABI vs C API difference for `thread_create`
- **C API**: `thread_create(handle, routine, arg)` - allocates stack internally via `mem_alloc`
- **ABI**: `thread_create(handle, routine, arg, stack_space)` - stack already allocated
- The C API function must allocate `DEFAULT_STACK_SIZE` bytes, then invoke the ABI-level syscall

### ABI vs C API difference for `mem_alloc`
- **C API**: size parameter is in **bytes**
- **ABI**: size parameter is in **blocks** (multiples of `MEM_BLOCK_SIZE`)
- C API must convert: `blocks = (size + MEM_BLOCK_SIZE - 1) / MEM_BLOCK_SIZE`

### Thread wrapper function
The wrapper is crucial - it must:
1. Set SPP=0 (user mode) and SPIE=1 in sstatus
2. Set sepc to the actual thread body function
3. Execute `sret` to "return" to user mode and start executing the body
4. After body returns, call `thread_exit()` syscall
5. The wrapper itself runs in supervisor mode

### Register saving in trap.S
Save ALL 32 registers (including x0 for alignment). This is safe and simple.
The trap handler in C++ can freely use any registers since they're all saved.

### Interrupt nesting prevention
- On trap entry, SIE is automatically cleared by hardware
- Re-enable interrupts only when returning to user mode via `sret`
- Keep track of nested interrupt disable count if needed

### Console buffer synchronization
- If kernel runs on shared stack (no preemption of kernel): simple check-and-insert without semaphores for the internal buffer operations
- If preemption during kernel: use semaphores for buffer access

---

## Reference: Friend's Project Structure

> **Note:** The friend's project (lenin-projekat/) was consulted for understanding the general
> architecture patterns. The following aspects were observed and may influence design:
> - File organization: `h/` for headers, `src/` for implementation
> - Singleton pattern for MemoryAllocator, Scheduler, Console
> - Minimal context (SP + RA only) for thread switching
> - Delta-encoded sleeping queue in Scheduler
> - 4-semaphore buffer pattern for Console I/O
> - Generic `List<T>` template for linked lists
> - Wrapper function approach for starting threads in user mode
>
> Our implementation will follow similar patterns where they make sense but will
> differ in specific implementation details as we see fit.
