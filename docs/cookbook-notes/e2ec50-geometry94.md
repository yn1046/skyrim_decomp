# 0xe2ec50 Obje2ec50::Functione2ec50

<!-- tags: construct/loop -->

- Function: 0xe2ec50 Obje2ec50::Functione2ec50
- Label: GUESS(low)
- Outcome: unsolved
- Cause: other
- Best score: 662/1049 (aligned_matching_bytes)
- Attempts: 10

## What differed

662/1049 aligned. Search loop matches, but the file opener uses a reused argument slot and the success flag moves after handle cleanup.

## Spellings tried that did not help

Matched the font flag mask, cached the first matching index, reused loader states and modeled the two-resource result setter.

## Spelling that fixed it

Unsolved. The lifetime of the three state temporaries changes stack placement. Returning a local success flag also changed the search registers.
