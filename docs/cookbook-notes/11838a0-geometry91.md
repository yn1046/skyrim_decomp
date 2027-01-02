# 0x11838a0 GFxDrawTextImpl::SetFilters

<!-- tags: wall/register-schedule -->

- Function: 0x11838a0 GFxDrawTextImpl::SetFilters
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 960/1094 (aligned_matching_bytes)
- Attempts: 7

## What differed

Initializing the shadow colors at the end matches the defaults. The flags and the first blur value are read at different points.

## Spellings tried that did not help

Used the shared filter defaults, packed blur values and a common offset calculation for glow and drop shadow.

## Spelling that fixed it

Unsolved. The shadow setter may take packed blur components and flags separately from the source filter.
