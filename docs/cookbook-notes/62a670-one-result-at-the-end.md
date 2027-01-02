# 0x62a670 BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator>::CopyTo<BSTArrayHeapAllocator>

<!-- tags: wall/register-schedule, construct/vector, construct/loop, sibling/fo4 -->

- Function: 0x62a670 BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator>::CopyTo<BSTArrayHeapAllocator>
- Label: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0)
- Outcome: fixed
- Cause: register-allocation
- Best score: 573/573
- Attempts: two earlier give-up records

## What differed

With the merged `BSTArray::CopyTo` and `Add` as a function of its own, every call agreed and two registers stayed swapped.

## Spellings tried that did not help

- An early `return false` and a final `return true`.
- Range-based loops, one counter for both branches, and a result that starts as true.
- One shared loop with the cut-off after it: 501 and 510 bytes instead of 573.

## Spelling that fixed it

Specialise the member for this element and keep one result, which starts as false, is set at the end of each successful branch and is returned once. `Add` stays out of line at 0x62e350.

```cpp
bool copied = false;
if (a_to.QSize() >= QSize()) {
    // overwrite the old pairs
    a_to.SetSize(QSize());
    copied = true;
} else if (a_to.Reserve(QSize())) {
    // overwrite the old pairs, append the rest
    copied = true;
}
return copied;
```
