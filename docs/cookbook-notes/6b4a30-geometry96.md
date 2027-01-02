# 0x6b4a30 Obj6b4a30::Function6b4a30

<!-- tags: wall/inlining -->

- Function: 0x6b4a30 Obj6b4a30::Function6b4a30
- Label: GUESS(low)
- Outcome: unsolved
- Cause: other
- Best score: 282/1149 (aligned_matching_bytes)
- Attempts: 4

## What differed

The temporary handles occupy different slots, and branches around the activity switch and target cleanup differ.

## Spellings tried that did not help

Separated handle resolution from the self test, kept a raw tracked pointer and tried a resolving smart pointer wrapper.

## Spelling that fixed it

Unsolved. Resolution may use a value wrapper with a different temporary lifetime and exception state.
