# 0x34d330 Obj34d330::Function34d330

<!-- tags: wall/register-schedule -->

- Function: 0x34d330 Obj34d330::Function34d330
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 540/1100 (aligned_matching_bytes)
- Attempts: 10

## What differed

540/1100 aligned. Both functor cleanup ranges start at different offsets and the temporary count occupies a different stack slot.

## Spellings tried that did not help

Used shared Add and RemoveFast, resolved leveled forms, tested separate bound item arrays and moved the available count outside the actor branch.

## Spelling that fixed it

Unsolved. The list end accessor was sometimes emitted out of line. Different inlining and lifetime of the numeric result affect both loops.
