# 0x71abb0 Obj71abb0::Function71abb0

<!-- tags: wall/register-schedule -->

- Function: 0x71abb0 Obj71abb0::Function71abb0
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 401/1061 (aligned_matching_bytes)
- Attempts: 4

## What differed

The nested handle traversal uses different register saves and a longer shared exit for failed actor checks.

## Spellings tried that did not help

Compared direct and returned handle ownership, array references and fast floating point for the distance gates.

## Spelling that fixed it

Unsolved. Cleanup placement likely differs between an inlined visitor and the explicit nested loops.
