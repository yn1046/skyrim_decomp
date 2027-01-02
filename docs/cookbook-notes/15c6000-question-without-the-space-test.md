# 0x15c6000 UI_detailsPage::AskDownloadAgain

<!-- tags: wall/inlining, construct/constructor -->

- Function: 0x15c6000 UI_detailsPage::AskDownloadAgain
- Label: GUESS(low)
- Outcome: fixed
- Cause: inlining
- Best score: 597/597
- Attempts: one earlier give-up record

## What differed

The drafts lacked two statements: the space before the name of the content, and the call that switches button 1 off.

## Spellings tried that did not help

- The body of `LoadOrder::AskDelete`, which has neither statement.
- A named constant for the one-space string: the compiler then counts its length at run time.

## Spelling that fixed it

Start from the merged `UI_detailsPage::AskDownload` without its branch for a full disk. The dialog constructor is inlined, and the recipe is the same.

```cpp
text += " ";
text += content->name.c_str();
text += Localize(g_questionMark);
Button(kGetButton)->SetActive(false);
```
