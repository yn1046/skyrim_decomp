# 0x15f9ba0 Sizing::mpSizer::Add

<!-- tags: wall/register-schedule, construct/constructor -->

- Function: 0x15f9ba0 Sizing::mpSizer::Add
- Label: GUESS(low)
- Outcome: fixed
- Cause: register-allocation
- Best score: 198/198
- Attempts: one earlier give-up record

## What differed

The sizer and the element had exchanged registers.

## Spellings tried that did not help

- The new item kept in a local before it is appended.
- The members of the item set in many orders.

## Spelling that fixed it

Let the constructor of the item take the sizer and the element by reference, as the merged `Insert` does.

```cpp
items.push_back(new SizerItem(*this, *a_element, a_proportion, a_flags, a_border));
```
