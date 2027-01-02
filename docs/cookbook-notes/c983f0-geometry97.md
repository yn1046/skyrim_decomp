# 0xc983f0 Objc983f0::Functionc983f0

<!-- tags: wall/inlining -->

- Function: 0xc983f0 Objc983f0::Functionc983f0
- Label: GUESS(low)
- Outcome: unsolved
- Cause: other
- Best score: 287/976 (aligned_matching_bytes)
- Attempts: 1

## What differed

287/976 aligned. Frame size, saved registers and branch placement around the triangle reduction differ.

## Spellings tried that did not help

Used common vector math and interpolation, swapping paired segment points and comparing the cached face coordinates.

## Spelling that fixed it

Unsolved. The variable vertex removal index and separate closest pair results may change the live ranges around both triangle tests.
