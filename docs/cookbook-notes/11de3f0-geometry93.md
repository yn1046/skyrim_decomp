# 0x11de3f0 Obj11de3f0::Function11de3f0

<!-- tags: wall/register-schedule -->

- Function: 0x11de3f0 Obj11de3f0::Function11de3f0
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 812/1144 (aligned_matching_bytes)
- Attempts: 4

## What differed

At 812/1144 the grid limit is loaded before rounding the first row. The second column rounds before the row delta has been formed.

## Spellings tried that did not help

Clipped grid coordinates, gathered cell indices, used the shared partition logic and removed duplicate indices in reverse with a scratch array.

## Spelling that fixed it

Unsolved. A shared position-to-cell helper may take both coordinates together. Changing the output references also shifts the saved loop bounds.
