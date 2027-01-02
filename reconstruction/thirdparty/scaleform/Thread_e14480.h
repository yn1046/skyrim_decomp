// Source exposure: mixed (CrashLogger PDB names; the Fallout 4 sibling decompilation; merged units; the pinned image listing).
// SPDX-License-Identifier: CC0-1.0
// Code origin: original reconstruction from the pinned image listing; the declarations of Thread::Start and Thread_Win32StartFn follow momusdigital/f4_decomp@ac7151ed (CC0-1.0).
// Thread: STANDIN CRASHLOGGER_PDB(59818@2026.10.24); declared again because the merged Thread_e14ce0.h does not declare this function
// Thread::Start, Thread_Win32StartFn: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0)
// a_initialState, a_thread, a_delay: GUESS(low)
// Thread::Functione14480, unk10, flags, unk44, exitCode, Wait, AddToRunningThreads, RemoveFromRunningThreads, kInfiniteDelay: GUESS(low)
// suspendCount, stackSize, priority, handle: GUESS(low); after the members that unmapped/support/Thread_e144a0.h has at these offsets; stackSize is stack there
// ThreadState, kNotRunning, kRunning, kSuspended, kStarted, kStartSuspended: GUESS(low)
// GRefCountImpl: from GRefCountImpl.h, labelled there; GAtomicInt: from GFxSpriteDef_d5a700.h, labelled there
#pragma once

#include <cstddef>
#include <cstdint>

#include "GFxSpriteDef_d5a700.h"
#include "GRefCountImpl.h"

// The function every new system thread begins in; it runs the Thread it is given.
unsigned int Thread_Win32StartFn(void* a_thread);

// guess: what a thread is doing.
enum ThreadState : std::int32_t
{
    kNotRunning = 0,
    kRunning = 1,
    kSuspended = 2
};

// A system thread that can be started, suspended and waited for.
// Partial view: its own virtual functions are not declared in their slots, so Start stands here as an ordinary member.
class Thread : public GRefCountImpl
{
public:
    // The flag that the merged Suspend at 0xe14ce0 asks for before it suspends the thread.
    static constexpr std::uint32_t kStarted = 1;
    // The flag of a thread that was asked to start suspended.
    static constexpr std::uint32_t kStartSuspended = 8;
    // The delay that makes Wait wait until the thread has ended.
    static constexpr std::uint32_t kInfiniteDelay = 0xFFFFFFFF;

    ThreadState Functione14480() const;  // compared: 0xe14480
    bool Start(ThreadState a_initialState);  // compared: 0xe14c00; the class table holds it in slot 5
    bool Wait(std::uint32_t a_delay);

    static void AddToRunningThreads(Thread* a_thread);
    static void RemoveFromRunningThreads(Thread* a_thread);

    std::uint8_t unk10[0x20];               // 10
    GAtomicInt<std::uint32_t> flags;        // 30
    GAtomicInt<std::int32_t> suspendCount;  // 34
    std::uint64_t stackSize;                // 38
    std::int32_t priority;                  // 40
    std::uint32_t unk44;                    // 44
    void* handle;                           // 48
    std::int32_t exitCode;                  // 50
};
static_assert(offsetof(Thread, flags) == 0x30, "Thread::flags offset");
static_assert(offsetof(Thread, suspendCount) == 0x34, "Thread::suspendCount offset");
static_assert(offsetof(Thread, handle) == 0x48, "Thread::handle offset");
static_assert(offsetof(Thread, exitCode) == 0x50, "Thread::exitCode offset");
