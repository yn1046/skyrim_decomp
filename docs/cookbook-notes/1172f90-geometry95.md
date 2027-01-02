# 0x1172f90 Obj1172f90::Function1172f90

<!-- tags: wall/register-schedule -->

- Function: 0x1172f90 Obj1172f90::Function1172f90
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 876/1173 (aligned_matching_bytes)
- Attempts: 9

## What differed

876/1173 aligned. The stack layout matches but the cache entry release still tests the pointer again before deleting it. Saved registers differ.

## Spellings tried that did not help

Used reference owners, compare-exchange loops for stream modes, a stateless table functor and a scoped wrapper over the heap buffer.

## Spelling that fixed it

Unsolved. Sharing one texture type across the cache and factory changed stack slots. A separate base for cached entries improved the placement of temporaries.
