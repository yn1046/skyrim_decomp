# 0xc82b70 Objc82b70::Functionc82b70

<!-- tags: wall/register-schedule -->

- Function: 0xc82b70 Objc82b70::Functionc82b70
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 635/971 (aligned_matching_bytes)
- Attempts: 6

## What differed

635/971 aligned. The frame saves one less vector register, and the final normal is read from the output twice.

## Spellings tried that did not help

Used shared collision output, transforms, monitor and vector math. Tried fast math for sqrtf and changed the contact range test.

## Spelling that fixed it

Unsolved. The compiler may need to keep the direction live over the inverse root and reuse it for the final scaling.
