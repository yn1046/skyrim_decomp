# 0xdadbe0 FormatPoint

<!-- tags: wall/control-flow, wall/layout -->

- Function: 0xdadbe0 FormatPoint
- Label: GUESS(low)
- Outcome: fixed
- Cause: instruction-order
- Best score: 630/630
- Attempts: one earlier give-up record; the later session started from the merged `FormatRectangle`

## What differed

The order of the loads before the last text is created.

## Spellings tried that did not help

- The text created directly through the string context, with or without a local for its description.
- Two separate locals instead of an array of two texts: another stack layout.
- The whole body inside the test of the point.

## Spelling that fixed it

Keep the string manager in a local of its own before the last text is created. The fixed texts are external arrays, as in the
merged `FormatRectangle` and `FormatMatrix`.
