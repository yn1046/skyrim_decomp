# 0xeb6770 Objeb6770::Functioneb6770

<!-- tags: wall/inlining -->

- Function: 0xeb6770 Objeb6770::Functioneb6770
- Label: GUESS(low)
- Outcome: unsolved
- Cause: other
- Best score: 771/1166 (aligned_matching_bytes)
- Attempts: 6

## What differed

771/1166 aligned. The archive mask spills before the first test and the file scan advances a pointer rather than indexing the entry array.

## Spellings tried that did not help

Inlined the shared directory search twice, used counted archive owners, and scanned masked file sizes with both while and for loops.

## Spelling that fixed it

Unsolved. The extra reload affects register pressure. Preserve the separator precondition; the original returns with the lock held if there is no separator.
