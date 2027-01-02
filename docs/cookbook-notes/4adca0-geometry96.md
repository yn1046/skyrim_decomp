# 0x4adca0 Obj4adca0::Function4adca0

<!-- tags: wall/register-schedule -->

- Function: 0x4adca0 Obj4adca0::Function4adca0
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 462/1166 (aligned_matching_bytes)
- Attempts: 4

## What differed

Vector shuffles and constant loads use different registers, with some DirectXMath references still unbound.

## Spellings tried that did not help

Packed three points with DirectXMath, used unaligned loads and evaluated the depth test before the four region flags.

## Spelling that fixed it

Unsolved. The compiler may schedule the lane packing differently when the test helper takes registers by value.
