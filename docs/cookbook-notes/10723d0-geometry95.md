# 0x10723d0 Obj10723d0::Function10723d0

<!-- tags: construct/loop -->

- Function: 0x10723d0 Obj10723d0::Function10723d0
- Label: GUESS(low)
- Outcome: unsolved
- Cause: other
- Best score: 1055/1187 (aligned_matching_bytes)
- Attempts: 7

## What differed

1055/1187 aligned. Hinge motor handling keeps an extra null value and shifts the later pose loop. The last equal-size build differs in EH references.

## Spellings tried that did not help

Used the shared constraint types, a matcher allocator with constructor cleanup and two stack buffers rounded to 128 bytes.

## Spelling that fixed it

Unsolved. The allocation cleanup needs class-specific delete. Calculating the block end before the slab tests helps MSVC share a widened size across both buffers.
