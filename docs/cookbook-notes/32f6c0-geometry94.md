# 0x32f6c0 Obj32f6c0::Function32f6c0

<!-- tags: wall/register-schedule -->

- Function: 0x32f6c0 Obj32f6c0::Function32f6c0
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 40/1096 (aligned_matching_bytes)
- Attempts: 3

## What differed

The switch includes an inline table, and the compared register saves and case layout differ around the dispatch.

## Spellings tried that did not help

Reconstructed the hit condition switch and expanded hand selection in each spell branch.

## Spelling that fixed it

Unsolved. The comparator may lose alignment at the jump table, and the shared zero result cases may be folded differently.
