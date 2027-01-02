# 0x8e1ff0 Obj8e1ff0::Function8e1ff0

<!-- tags: construct/loop -->

- Function: 0x8e1ff0 Obj8e1ff0::Function8e1ff0
- Label: GUESS(low)
- Outcome: unsolved
- Cause: other
- Best score: 748/1128 (aligned_matching_bytes)
- Attempts: 3

## What differed

The compiler keeps the missing index through the loop and reloads the array allocator interface inside it.

## Spellings tried that did not help

Modeled the path cursor, aligned origin and hit records, then cached the path and separated the rounding fallback.

## Spelling that fixed it

Unsolved. The traversal state and array insertion probably keep the sentinel live across more calls.
