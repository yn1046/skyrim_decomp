# 0x5293a0 Obj5293a0::Obj5293a0

<!-- tags: wall/register-schedule -->

- Function: 0x5293a0 Obj5293a0::Obj5293a0
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 1035/1064 (aligned_matching_bytes)
- Attempts: 8

## What differed

The constructor now has the expected size but the first child lookup swaps the registers for the root and its array.

## Spellings tried that did not help

Modeled queue construction, corrected cleanup lifetimes from exception data and tested counted child access and an extraction helper.

## Spelling that fixed it

Unsolved. The ownership and access pattern of the loaded root likely determine allocation across the first lookup.
