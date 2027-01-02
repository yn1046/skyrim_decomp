# 0x5a9cb0 Obj5a9cb0::Function5a9cb0

<!-- tags: wall/register-schedule -->

- Function: 0x5a9cb0 Obj5a9cb0::Function5a9cb0
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 961/1188 (aligned_matching_bytes)
- Attempts: 4

## What differed

An early shared pointer release is inlined and the callback construction is shorter than expected.

## Spellings tried that did not help

Used the shared request and formatting types, a callable with an external copy constructor, direct array release and a source type switch.

## Spelling that fixed it

Unsolved. The deferred callback may use a game allocator specialization and a different copy boundary.
