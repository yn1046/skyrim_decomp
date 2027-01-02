# 0x10e4c90 hkCpuJobThreadPool::ctor

<!-- tags: wall/register-schedule, construct/constructor, sibling/fnv -->

- Function: 0x10e4c90 hkCpuJobThreadPool::ctor
- Label: CRASHLOGGER_PDB(59818@2026.10.24)
- Outcome: fixed
- Cause: instruction-order
- Best score: not known for the earlier record
- Attempts: 1 earlier give-up record, then 13 measured versions

## What differed

One store in the loop over the workers stood a few lines too early, and the test for the largest number of workers differed.

## Spellings tried that did not help

- `GetSystemInfo` for the number of processors, as in New Vegas.
- Copying a thread priority. Skyrim has none here.
- Copying the size of the timer buffer before the size of the stack.
- Reading the number of the worker back from the member: much worse.

## Spelling that fixed it

The two flags of a worker are plain `bool`, not `hkBool`, whose inline assignment appears to move the stores. The limit is
written with `>=`, as in the merged `SetNumThreads`. Both changed in one step.

```cpp
worker.isKilled = false;
worker.clearTimers = false;
```

The number of processors comes from the merged function at 0xab37d0.
