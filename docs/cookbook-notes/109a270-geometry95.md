# 0x109a270 Obj109a270::Function109a270

<!-- tags: wall/register-schedule -->

- Function: 0x109a270 Obj109a270::Function109a270
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 522/1181 (aligned_matching_bytes)
- Attempts: 10

## What differed

522/1181 aligned. The contact copy uses the right fields but the property lookup and normalized direction use different saved registers.

## Spellings tried that did not help

Used a typed contact list, a borrowed ID, extra property access, a SIMD dot helper and a member-wise copy into a new contact slot.

## Spelling that fixed it

Unsolved. Reading the ID by reference delays its load. The compiler still keeps the skip flag out of the stack and packs the frame more tightly.
