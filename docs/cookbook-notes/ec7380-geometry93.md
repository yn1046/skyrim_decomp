# 0xec7380 Objec7380::Functionec7380

<!-- tags: abi/exception -->

- Function: 0xec7380 Objec7380::Functionec7380
- Label: GUESS(low)
- Outcome: unsolved
- Cause: other
- Best score: 186/1063 (aligned_matching_bytes)
- Attempts: 6

## What differed

At 186/1063 the code length agrees but the frame is larger. The stored archive reference gets unwind coverage before the first buffered copy.

## Spellings tried that did not help

Read cached data before mapping the archive. Tested separate lock and window references, inline diagnostics and a returned archive reference.

## Spelling that fixed it

Unsolved. The read helper may return the reference by value. That moved cleanup closer to the map call but lost the initial empty reference store.
