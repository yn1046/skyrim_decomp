# 0xbb4e00 Objbb4e00::Functionbb4e00

<!-- tags: wall/register-schedule -->

- Function: 0xbb4e00 Objbb4e00::Functionbb4e00
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 776/1003 (aligned_matching_bytes)
- Attempts: 7

## What differed

776/1003 aligned. The first clamp and frame math match but the fallback path and reference temporaries spill differently.

## Spellings tried that did not help

Used the shared error buffer, a bounded percentage, binding fallback, a temporary animation reference and array growth with initialized indices.

## Spelling that fixed it

Unsolved. The conditional copy keeps an extra slot live until the reference releases. A conversion operator and named getter produced the same code.
