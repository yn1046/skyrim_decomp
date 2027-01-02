# 0xcfe590 Objcfe590::Functioncfe590

<!-- tags: construct/loop -->

- Function: 0xcfe590 Objcfe590::Functioncfe590
- Label: GUESS(low)
- Outcome: unsolved
- Cause: other
- Best score: 305/1125 (aligned_matching_bytes)
- Attempts: 10

## What differed

At 305/1125 the switch reorders entity tests. The ordered conditionals instead combine several updates to the byte count at the end of the loop.

## Spellings tried that did not help

Used the shared UTF-8 codec and heap. Tested a visible string assignment body, fixed and signed lengths, a character helper and a switch.

## Spelling that fixed it

Unsolved. An out-of-line assignment with a visible body helps keep capacity and data live. The signed append still tests the encoded character length.
