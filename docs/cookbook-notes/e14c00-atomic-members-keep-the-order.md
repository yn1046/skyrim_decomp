# 0xe14c00 Thread::Start

<!-- tags: wall/register-schedule, sibling/fo4 -->

- Function: 0xe14c00 Thread::Start
- Label: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0)
- Outcome: fixed
- Cause: instruction-order
- Best score: 223/223
- Attempts: one earlier give-up record

## What differed

The compiler read the stack size before it stored the start flags. The original reads it after.

## Spellings tried that did not help

- Plain `volatile` members with a direct store: the stack size is still read too early.
- `std::atomic` members with acquire and release: many more differences.
- A local for the flags: the same early read.
- An `if`/`else` around the store: additional jumps.
- A `volatile` stack size: the right order, but a load of the wrong width.

## Spelling that fixed it

Declare the flags and the suspend count as the library's `GAtomicInt`, with an assignment that passes the address of the value to a small function that does the write. The later read then stays behind it. The form of that assignment is a guess. The stack size remains a plain 64-bit member.

```cpp
GAtomicInt<std::uint32_t> flags;
GAtomicInt<std::int32_t> suspendCount;

suspendCount = 0;
flags = a_initialState == kRunning ? 0 : kStartSuspended;
```
