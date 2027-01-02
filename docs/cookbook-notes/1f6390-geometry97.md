# 0x1f6390 Obj1f6390::Function1f6390

<!-- tags: wall/register-schedule -->

- Function: 0x1f6390 Obj1f6390::Function1f6390
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 254/1186 (aligned_matching_bytes)
- Attempts: 4

## What differed

Prefix initialization is shorter, with different stack offsets and a conflicting binding advisory for the copy import.

## Spellings tried that did not help

Separated delimiter handling, tested indexed lookup and moved the search buffers outside the loop.

## Spelling that fixed it

Unsolved. The original may construct a reusable search object before visiting the first entry.
