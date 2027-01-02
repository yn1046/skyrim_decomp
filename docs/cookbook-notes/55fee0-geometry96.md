# 0x55fee0 Obj55fee0::Obj55fee0

<!-- tags: wall/register-schedule -->

- Function: 0x55fee0 Obj55fee0::Obj55fee0
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 715/1160 (aligned_matching_bytes)
- Attempts: 6

## What differed

The temporary changes the stack frame. Several cleanup references remain unbound and the activity flags use different stores.

## Spellings tried that did not help

Used the shared arrays and heap, grouped the participant state and passed its temporary by const reference.

## Spelling that fixed it

Unsolved. The original participant wrapper likely has a different construction and destruction order.
