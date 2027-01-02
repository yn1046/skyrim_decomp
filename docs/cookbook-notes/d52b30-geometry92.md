# 0xd52b30 Objd52b30::SetVariableArray

<!-- tags: construct/loop -->

- Function: 0xd52b30 Objd52b30::SetVariableArray
- Label: GUESS(low)
- Outcome: unsolved
- Cause: other
- Best score: 317/1070 (aligned_matching_bytes)
- Attempts: 4

## What differed

The best length is 1068/1068. First difference at +0x240: the value loop walks a pointer instead of scaling a 32-bit index by 24.

## Spellings tried that did not help

Adapted the array-size setter with six typed loops, scoped script values and a shared or local index.

## Spelling that fixed it

Unsolved. Loop strength reduction on the value case differs. The alignment metric stops at the jump table before any of the case bodies.
