# 0x57ec70 Obj57ec70::Obj57ec70

<!-- tags: wall/register-schedule -->

- Function: 0x57ec70 Obj57ec70::Obj57ec70
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 323/980 (aligned_matching_bytes)
- Attempts: 2

## What differed

The prologue saves the registers differently and the compiler omits the intermediate event sink dispatch table store.

## Spellings tried that did not help

Used a menu constructor with a secondary event sink, the shared data producer, and a scoped resource and view options holder.

## Spelling that fixed it

Unsolved. The secondary base constructor and resource lifetime may alter the compiler's construction and unwind sequence.
