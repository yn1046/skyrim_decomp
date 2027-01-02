# 0xdb13c0 Objdb13c0::Functiondb13c0

<!-- tags: wall/register-schedule -->

- Function: 0xdb13c0 Objdb13c0::Functiondb13c0
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 893/1049 (aligned_matching_bytes)
- Attempts: 5

## What differed

At 893/1049 the scale mode register changes and the corner cases fail to share exits. That draft also downcast a string temporary unsafely.

## Spellings tried that did not help

Compared interned names by version and resolved alignment from pairs of letters. Tested nested conditions, switches and a decoding helper.

## Spelling that fixed it

Unsolved. Using a containing string fixed the cast. Computing both characters first made the length guard a short branch and changed register allocation.
