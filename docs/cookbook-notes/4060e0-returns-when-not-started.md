# 0x4060e0 TrapTargetEntry::SendTrapHitStart

<!-- tags: wall/control-flow, wall/layout, abi/virtual -->

- Function: 0x4060e0 TrapTargetEntry::SendTrapHitStart
- Label: GUESS(low)
- Outcome: fixed
- Cause: branch-layout
- Best score: 457/457
- Attempts: one earlier give-up record

## What differed

A compare and a jump at the very start were missing. After that, three members were read at wrong offsets: the handle, the flags and the material.

## Spellings tried that did not help

- Use the stored vectors instead of the call to `0x4062b0`, or let that call write into members.
- Resolve both handles first, or the handle of the trap first.
- Test a flag bit, the counter or the trap at the start.

## Spelling that fixed it

The function has a second parameter and returns at once when it is false. An unused aligned vector in the class had moved the early members; without it the offsets agree. The rest follows the merged `Function405eb0`, without its waiting time and its last virtual call.

```cpp
void TrapTargetEntry::SendTrapHitStart(TrapEntry* a_trap, bool a_started)
{
    if (!a_started) {
        return;
    }
```
