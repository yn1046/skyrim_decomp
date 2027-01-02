# 0x11fc480 Owner11fc6c0::Callee11fc480

<!-- tags: construct/float, wall/register-schedule, sibling/fo4 -->

- Function: 0x11fc480 Owner11fc6c0::Callee11fc480
- Label: GUESS(low)
- Outcome: fixed
- Cause: float-codegen
- Best score: 204/559 aligned matching bytes in the earlier record
- Attempts: 1 earlier give-up record, then 18 measured versions

## What differed

In the branch with two crossings, the direction test came too late between the calculations of the two points, and the
registers there differed. Before that, the two fractions were calculated in the wrong order.

## Spellings tried that did not help

- Four scalar roots, or the crossings as a middle point plus and minus an offset.
- Scaling each finished point with `*=`.
- Testing the reciprocal instead of the difference, or storing the test in a `bool`.
- One helper called with the root and the negated root.
- `std::swap` for the exchange of the axes.

## Spelling that fixed it

Two changes:

- Build each crossing as a point with the reciprocal inside the constructor arguments.
- Take the fraction from the point that is already stored in the result, through a small inline helper. Fallout 4 uses the
  local values there.

```cpp
a_contact.fraction = (a_contact.point.x - a_start.x) * a_inverseDeltaX;
```
