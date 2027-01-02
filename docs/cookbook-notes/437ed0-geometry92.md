# 0x437ed0 Obj437ed0::Obj437ed0

<!-- tags: wall/register-schedule -->

- Function: 0x437ed0 Obj437ed0::Obj437ed0
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 397/1035 (aligned_matching_bytes)
- Attempts: 4

## What differed

The constructor saves different registers and uses a different frame around the guarded channel searches.

## Spellings tried that did not help

Modeled source ownership in a base, grouped the last channel with modifiers and scoped the growth adapter.

## Spelling that fixed it

Unsolved. The thread context and allocator guard lifetimes may change stack layout across both loops.
