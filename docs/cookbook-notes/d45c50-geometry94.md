# 0xd45c50 Objd45c50::Functiond45c50

<!-- tags: wall/register-schedule -->

- Function: 0xd45c50 Objd45c50::Functiond45c50
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 1096/1133 (aligned_matching_bytes)
- Attempts: 10

## What differed

1096/1133 aligned. The renderer and log assignment interleave differently with reads of the visible rectangle before BeginDisplay.

## Spellings tried that did not help

Used the topmost-level helper pattern, scalar matrix rows, typed context pointers, inline identity setup and a by-value display color.

## Spelling that fixed it

Unsolved. MSVC schedules rectangle loads ahead of the final log write. Isolating BeginDisplay helped only the tail of argument setup.
