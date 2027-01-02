// Source exposure: mixed (the pinned image listing and its run-time type information; CrashLogger PDB names; merged units; through hkReferencedObject_aac9a0.h, the sources named there).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// hkJobThreadPool: EXE_RTTI
// hkCpuJobThreadPool: EXE_RTTI STANDIN; only what these functions need is declared
// hkCpuJobThreadPool::hkCpuJobThreadPool, setLockMode: CRASHLOGGER_PDB(59818@2026.10.24); there setLockMode is a member of hkReferencedObject
// Acquire, Release, handle, WorkerThreadData, thread, isKilled, semaphore, WaitForCompletion, workerThreads, workerIsFinished, numThreads: GUESS(low); offsets and sizes are from the listing
// shared, index, processor, clearTimers, timerStart, timerEnd, jobQueue, timerBufferSize, stackSize, threadName: GUESS(low); as in the merged hkCpuJobThreadPool_10e5130.h
// isRunning: GUESS(low); as in the merged hkSemaphore_10e4ee0.h
// Start, StartRoutine, m_thread, threadId, a_startAddress, a_argument, a_name, a_stackSize: GUESS(low); as in the merged hkgpJobQueue_1162590.h
// kLockModeNone: GUESS(low); as in the merged Owneraa28b0.cpp
// SharedWorkerData, hkCpuJobThreadPoolSettings, a_settings, a_mode, a_count, kLockModeLocked, kMaxWorkerThreads: GUESS(low)
// hkThread, hkSemaphore: GUESS(low) STANDIN; only what these functions need is declared
// hkResult: from generated/crashlogger_pdb/types/hkResult.h, labelled there
#pragma once

#include <cstddef>
#include <cstdint>

#include "generated/crashlogger_pdb/types/hkResult.h"
#include "hkReferencedObject_aac9a0.h"

struct hkCpuJobThreadPoolSettings;

// A thread of the operating system.
class hkThread
{
public:
    // What a new thread runs.
    using StartRoutine = std::uint32_t(__stdcall*)(void* a_argument);

    ~hkThread();  // callee at 0xab3670

    hkResult Start(StartRoutine a_startAddress, void* a_argument, const char* a_name, std::int32_t a_stackSize);  // callee at 0xab3680

    void*         m_thread;  // 00
    std::uint64_t threadId;  // 08
};
static_assert(sizeof(hkThread) == 0x10, "hkThread size");

// A counter that threads wait on.
class hkSemaphore
{
public:
    ~hkSemaphore();  // callee at 0xc03c00

    void Acquire();                         // callee at 0xc03c10
    void Release(std::int32_t a_count = 1);  // callee at 0xc03c30

    void* handle;  // 00
};

// What the workers of a pool have in common: the queue they work on and how they were started.
struct SharedWorkerData
{
    SharedWorkerData();  // callee at 0x10e5280

    void*        jobQueue;          // 00
    hkSemaphore  workerIsFinished;  // 08
    std::int32_t numThreads;        // 10
    std::int32_t timerBufferSize;   // 14
    bool         isRunning;         // 18
    const char*  threadName;        // 20
    std::int32_t stackSize;         // 28
};
static_assert(sizeof(SharedWorkerData) == 0x30, "SharedWorkerData size");

// One worker of a pool: its thread and what that thread needs to know.
struct WorkerThreadData
{
    WorkerThreadData();  // callee at 0x10e5230

    SharedWorkerData* shared;       // 00
    hkThread          thread;       // 08
    std::int32_t      index;        // 18, the first worker has number 1
    std::int32_t      processor;    // 1C
    bool              isKilled;     // 20
    bool              clearTimers;  // 21
    hkSemaphore       semaphore;    // 28
    char*             timerStart;   // 30
    char*             timerEnd;     // 38
};
static_assert(sizeof(WorkerThreadData) == 0x40, "WorkerThreadData size");

// A group of threads that work on a job queue.
class hkJobThreadPool : public hkReferencedObject
{
public:
    // Has nothing of its own to give back.
    virtual ~hkJobThreadPool() {}
};

// Reference counts change without a lock.
constexpr std::int32_t kLockModeNone = 0;
// Reference counts change under a lock that all threads share.
constexpr std::int32_t kLockModeLocked = 1;

// Chooses how reference counts are guarded, for all objects.
// It is a free function here, because the included class does not declare it.
void setLockMode(std::int32_t a_mode);  // callee at 0xaa2ab0

// The pool whose workers are threads of the processor the game runs on.
class hkCpuJobThreadPool : public hkJobThreadPool
{
public:
    // The pool has room for this many workers but never uses the last place.
    static constexpr std::int32_t kMaxWorkerThreads = 12;

    explicit hkCpuJobThreadPool(const hkCpuJobThreadPoolSettings& a_settings);  // compared: 0x10e4c90
    virtual ~hkCpuJobThreadPool();

    void WaitForCompletion();  // callee at 0x10e4f40

    WorkerThreadData workerThreads[kMaxWorkerThreads];  // 010
    SharedWorkerData shared;                            // 310
};
static_assert(offsetof(hkCpuJobThreadPool, shared) == 0x310, "shared offset");
