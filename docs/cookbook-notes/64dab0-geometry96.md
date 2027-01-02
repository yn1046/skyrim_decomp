# 0x64dab0 Obj64dab0::Function64dab0

<!-- tags: abi/exception -->

- Function: 0x64dab0 Obj64dab0::Function64dab0
- Label: GUESS(low)
- Outcome: unsolved
- Cause: other
- Best score: 1132/1137 (aligned_matching_bytes)
- Attempts: 9

## What differed

1132/1137 aligned. The nine unwind states agree, but the last terminate range starts before the pointer test and ends before the context restore.

## Spellings tried that did not help

Used the shared handle table from TESQuest, captured the spin lock result as a bool and returned early for a missing reference or ID.

## Spelling that fixed it

Unsolved. MSVC places the final terminate state around the full inlined reference release. The target starts it at the virtual deletion call.
