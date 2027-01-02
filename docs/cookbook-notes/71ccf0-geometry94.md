# 0x71ccf0 Obj71ccf0::Function71ccf0

<!-- tags: wall/register-schedule -->

- Function: 0x71ccf0 Obj71ccf0::Function71ccf0
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 480/1092 (aligned_matching_bytes)
- Attempts: 3

## What differed

The spin guard destructor remains an out-of-line call, and the compiler uses a smaller frame for the actor pair.

## Spellings tried that did not help

Used the shared spin guard, a protected exclusion search and a static story manager, then tried a local lock scope.

## Spelling that fixed it

Unsolved. The lock scope and temporary handle lifetimes may cross the inlining threshold for the cleanup path.
