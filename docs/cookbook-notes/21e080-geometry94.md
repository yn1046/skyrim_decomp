# 0x21e080 Obj21e080::Function21e080

<!-- tags: wall/register-schedule -->

- Function: 0x21e080 Obj21e080::Function21e080
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 286/1092 (aligned_matching_bytes)
- Attempts: 3

## What differed

The compiler calls the binding constructor instead of expanding both constructions and uses a different memory context address calculation.

## Spellings tried that did not help

Built the paired bindings in a scratch array and used shared counted pointers for ownership and slot replacement.

## Spelling that fixed it

Unsolved. The pooled name copy and class allocation cleanup may change constructor inlining and exception lifetime.
