# 0x9278f0 Obj9278f0::Function9278f0

<!-- tags: construct/loop -->

- Function: 0x9278f0 Obj9278f0::Function9278f0
- Label: GUESS(low)
- Outcome: unsolved
- Cause: other
- Best score: 531/1109 (aligned_matching_bytes)
- Attempts: 4

## What differed

The binary search saves different locals and the allocator callback addresses move outside the inner loop.

## Spellings tried that did not help

Used the shared array templates, passed index pairs by reference and combined the insertion fallback with the array call.

## Spelling that fixed it

Unsolved. Live index pairs and loop bounds may drive the changed register use.
