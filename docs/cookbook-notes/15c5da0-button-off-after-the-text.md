# 0x15c5da0 UI_detailsPage::AskDelete

<!-- tags: wall/inlining, construct/constructor -->

- Function: 0x15c5da0 UI_detailsPage::AskDelete
- Label: GUESS(low)
- Outcome: fixed
- Cause: instruction-order
- Best score: 597/597
- Attempts: one earlier give-up record

## What differed

The earlier record had another stack frame and another place for the string. The last difference was the place of the call that switches the button off.

## Spellings tried that did not help

- Switch the button off at the start of the function: the same instructions in another order.
- Name the one-space string as a constant: the compiler then counts its length at run time.

## Spelling that fixed it

Use the asking branch of the merged `UI_detailsPage::AskDownload` with its inlined dialog constructor and its recipe, and switch the button off after the text is complete and before the area of the box.

```cpp
text += Localize(g_questionMark);
Button(kActionButton)->SetActive(false);
const UIRect area(1320.0f, 630.0f, 2520.0f, 1530.0f);
```
