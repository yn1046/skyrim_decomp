# 0x8235b0 CombatEquipment::Clear

<!-- tags: wall/register-schedule, construct/destructor, sibling/fo4 -->

- Function: 0x8235b0 CombatEquipment::Clear
- Label: GUESS(low)
- Outcome: fixed
- Cause: register-allocation
- Best score: 149/149
- Attempts: about 25 forms in the two earlier give-up records

## What differed

The draft saved its registers one stack slot lower, and it did not keep the zero for the three stores in a register.

## Spellings tried that did not help

- A loop by index, a helper that counts down, a count as wide as a pointer, a count passed by value, a reference to the element.
- A named zero, a helper that resets the members, and other forms of the release.

## Spelling that fixed it

Write the function as a member that calls an inline `BSTArray::Clear`, and let the smart pointers of the items release them in
their own destructor. The form of the array member follows an array clear of the Fallout 4 sibling for another element type.

```cpp
items.Clear();
```
