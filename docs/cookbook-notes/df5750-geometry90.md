# 0xdf5750 Objdf5750::Functiondf5750

<!-- tags: wall/register-schedule -->

- Function: 0xdf5750 Objdf5750::Functiondf5750
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 443/1007 (aligned_matching_bytes)
- Attempts: 6

## What differed

The cached and uncached paths use different saved locals and join the cleanup at different points.

## Spellings tried that did not help

Tried a cache lookup with a temporary key, a stack movie reader, explicit releases and scoped references for the file and cached movie.

## Spelling that fixed it

Unsolved. The file and movie handles may use distinct smart pointer types with their own release paths.
