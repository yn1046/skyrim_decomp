# 0x10e98a0 Obj10e98a0::Function10e98a0

<!-- tags: wall/register-schedule -->

- Function: 0x10e98a0 Obj10e98a0::Function10e98a0
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 773/1165 (aligned_matching_bytes)
- Attempts: 9

## What differed

773/1165 aligned. The split path comes before the single chunk emission and the minimum corner is carried across the material test.

## Spellings tried that did not help

Used the shared chunk, geometry and array types, a longest-axis helper, a saved upper bound and a shape key helper.

## Spelling that fixed it

Unsolved. MSVC moved the common split setup beside the mixed-material case. An early return after recursion and reversing the leaf condition did not help.
