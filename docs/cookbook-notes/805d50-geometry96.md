# 0x805d50 Obj805d50::Function805d50

<!-- tags: wall/register-schedule -->

- Function: 0x805d50 Obj805d50::Function805d50
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 701/1120 (aligned_matching_bytes)
- Attempts: 4

## What differed

701/1120 aligned. The first spill, stack reservation and XMM6 save differ even with separate cleanup sites.

## Spellings tried that did not help

Separated the two camera setup cases, force-inlined their shared light preparation and modeled the two allocation cleanups.

## Spelling that fixed it

Unsolved. Zeroing the transition state through floating-point fields moved a constant into a retained vector register. Other state types remain uncertain.
