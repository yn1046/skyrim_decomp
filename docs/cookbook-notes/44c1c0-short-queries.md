# 0x44c1c0 BGSPackageDataList::MoveTowardFront

<!-- tags: wall/inlining, wall/register-schedule, sibling/fo4 -->

- Function: 0x44c1c0 BGSPackageDataList::MoveTowardFront
- Label: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0)
- Outcome: fixed
- Cause: register-allocation
- Best score: 152/152
- Attempts: 5 in the earlier note; the later session started from the sibling's structure

## What differed

Two registers were swapped and the failure exit stood elsewhere. Wider indices put the search in the expected registers but changed the entry and the swap.

## Spellings tried that did not help

- Swapped ID references, other index widths and another return flow.
- One joined test for the two early exits.
- `std::swap` for the IDs or for both arrays.
- `break` in the search loop.

## Spelling that fixed it

Three inlined members: the search, which ends by setting its counter to the size, the bounds test, and the swap with the next item, which tests the bounds again. The function itself has two separate early exits.

```cpp
const unsigned int index = FindData(a_data);
if (index == 0) {
    return false;
}
if (!IsValidIndex(index)) {
    return false;
}

SwapWithNext(index - 1);
return true;
```
