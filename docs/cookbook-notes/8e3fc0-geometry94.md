# 0x8e3fc0 Obj8e3fc0::Function8e3fc0

<!-- tags: wall/register-schedule -->

- Function: 0x8e3fc0 Obj8e3fc0::Function8e3fc0
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 687/1106 (aligned_matching_bytes)
- Attempts: 6

## What differed

Most vector registers are saved together before constructing the segment instead of after the first size test.

## Spellings tried that did not help

Used the shared segment and sphere helpers, paired hit fractions and a separate return for missing zones.

## Spelling that fixed it

Unsolved. The loop exit and early blocked path appear to affect register preservation and reuse of the running distance.
