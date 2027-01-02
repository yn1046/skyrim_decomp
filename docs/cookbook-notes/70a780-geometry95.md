# 0x70a780 Obj70a780::Function70a780

<!-- tags: wall/register-schedule -->

- Function: 0x70a780 Obj70a780::Function70a780
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 340/1116 (aligned_matching_bytes)
- Attempts: 3

## What differed

The partner lookup and temporary line release save different locals and the failure paths share a different exit.

## Spellings tried that did not help

Modeled the memory context, partner handle, sound guard and reference-counted dialogue line with a category mask.

## Spelling that fixed it

Unsolved. The ownership of the returned line and the order of the fallback tests probably change the cleanup paths.
