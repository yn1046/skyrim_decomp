# 0xc41e30 Objc41e30::Functionc41e30

<!-- tags: construct/loop -->

- Function: 0xc41e30 Objc41e30::Functionc41e30
- Label: GUESS(low)
- Outcome: unsolved
- Cause: other
- Best score: 573/975 (aligned_matching_bytes)
- Attempts: 8

## What differed

573/975 aligned. The row count stays in a register across the allocator calls, and a zero is kept live through both loops.

## Spellings tried that did not help

Used hkLocalPointerMap, slot iterators with a wide result, a rounded edge block and separate source and output indices.

## Spelling that fixed it

Unsolved. A separate first-slot search improved the final iteration. The wide destination index and explicit capacity rounding did not recover the spills.
