# 0xc37c50 Objc37c50::Functionc37c50

<!-- tags: wall/register-schedule -->

- Function: 0xc37c50 Objc37c50::Functionc37c50
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 382/976 (aligned_matching_bytes)
- Attempts: 9

## What differed

382/976 aligned. Frame size, allocation of the quaternion and vector saves differ even with matching matrix calls.

## Spellings tried that did not help

Computed cylinder inertia with a local transform, an inline mass array and shared axis math. Tried separate input guards and fast math.

## Spelling that fixed it

Unsolved. The lifetime of the temporary rotation and when the array element initializes its center may affect slot reuse.
