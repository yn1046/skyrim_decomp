// Source exposure: mixed (the Fallout 4 sibling decompilation; community headers; merged units; CrashLogger PDB names; the pinned image listing).
// Code origin: adapted from momusdigital/f4_decomp@ac7151ed (CC0-1.0), checked against the pinned image
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_142030000_f_o2.cpp:1833
// SPDX-License-Identifier: CC0-1.0
// 0xe14c00 Thread::Start
// Adapted bodies: Thread::Start
#include "Thread_e14c00.h"

// Starts the system thread, running or suspended, once an earlier run of this object has ended; says whether it started.
// Precondition: the caller holds a reference of its own, because a failed start drops the one taken here before its last use of the object.
bool Thread::Start(ThreadState a_initialState)
{
    if (a_initialState == kNotRunning) {
        return false;
    }

    if ((suspendCount > 0 || (flags & kStarted) != 0) && !Wait(kInfiniteDelay)) {
        return false;
    }

    if (handle) {
        CloseHandle(handle);
        handle = nullptr;
    }

    // The new thread holds a reference, so the object outlives it.
    AddRef();
    AddToRunningThreads(this);

    exitCode = 0;
    suspendCount = 0;
    flags = a_initialState == kRunning ? 0 : kStartSuspended;

    handle = reinterpret_cast<void*>(_beginthreadex(nullptr, static_cast<unsigned>(stackSize), Thread_Win32StartFn, this, 0, nullptr));
    if (!handle) {
        flags = 0;
        // The game drops the reference first and then takes the thread off the list; the caller's reference keeps the object alive.
        Release();
        RemoveFromRunningThreads(this);
        return false;
    }
    return true;
}
