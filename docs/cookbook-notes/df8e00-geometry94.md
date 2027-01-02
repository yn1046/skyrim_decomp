# 0xdf8e00 Objdf8e00::Functiondf8e00

<!-- tags: wall/register-schedule -->

- Function: 0xdf8e00 Objdf8e00::Functiondf8e00
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 322/1047 (aligned_matching_bytes)
- Attempts: 10

## What differed

322/1047 aligned. The key, location and handle are at different frame offsets and null allocation paths fold into the error block.

## Spellings tried that did not help

Copied the image request, built a resource key and handled cache hits and misses. Tried GPtr adoption and scoped image creation.

## Spelling that fixed it

Unsolved. MSVC retained the heap in a register, changed the lifetimes of the owned temporaries and combined two tests after image creation.
