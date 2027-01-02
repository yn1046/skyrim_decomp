# 0xd15060 GASFunctionObject::Apply

<!-- tags: wall/register-schedule -->

- Function: 0xd15060 GASFunctionObject::Apply
- Label: GUESS(low)
- Outcome: fixed
- Cause: register-allocation
- Best score: 1014/1014 (aligned_matching_bytes)
- Attempts: 10

## What differed

At 1006/1014 the frame had the right members but the environment was stored before initializing the function and scope pointers.

## Spellings tried that did not help

Compared the receiver owners, argument stack and two invocation paths using the shared script frame and bound function as models.

## Spelling that fixed it

Declare the array owner after preparing the receiver. Keep it alive through invocation, stack cleanup and result assignment. In the frame constructor set the ownership flags and clear the two pointers before recording the environment, count and stack index.
