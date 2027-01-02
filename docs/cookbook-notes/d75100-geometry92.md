# 0xd75100 Objd75100::Functiond75100

<!-- tags: wall/register-schedule -->

- Function: 0xd75100 Objd75100::Functiond75100
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 367/1031 (aligned_matching_bytes)
- Attempts: 6

## What differed

At 367/1031 the frame length agrees but the event and callback context swap places. Count and timeout registers differ.

## Spellings tried that did not help

Used a local or heap operation list, an event, guarded handler array growth and reverse removal on partial registration.

## Spelling that fixed it

Unsolved. The event and notification data likely have different lifetime boundaries near registration and the second acquisition test.
