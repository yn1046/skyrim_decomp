// Source exposure: binary-analysis (the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; the start of one thread has the steps of the merged 0x13446c0 (unmapped/support/Owner13446c0_13446c0.cpp).
// SPDX-License-Identifier: CC0-1.0
// Adapted bodies: StartedThread1345dd0::Start, from Owner13446c0::Function13446c0 (unmapped/support/Owner13446c0_13446c0.cpp) of this project
// ThreadStarter1345dd0, Start, ThreadFunction1345dd0, names, numbers, Data, room, run, pool, firstIndex, count, workers, a_count, a_run: from ThreadGroup1345dd0.h, labelled there
// Worker1345dd0, StartedThread1345dd0: GUESS(low) STANDIN; named in ThreadGroup1345dd0.h
// Allocator3356368, g_allocator3356368, acquire, release: from Allocator3356368.h, labelled there
// ThreadTask1347f50, Unk_00, worker, a_worker, unk0000, threadId, unk8454, Optional1347f50, value, hasValue, a_value, task, unk08, id, handle, Launch1385700, a_name, a_number, a_text, g_text1af1b70: GUESS(low)
#pragma once

#include <cstddef>
#include <cstdint>
#include <new>

#include "Allocator3356368.h"
#include "ThreadGroup1345dd0.h"

extern const char g_text1af1b70[];  // data at 0x1af1b70

// guess: what a thread is to do: a function and the element it works on.
class ThreadTask1347f50
{
public:
    ThreadTask1347f50(ThreadFunction1345dd0 a_run, Worker1345dd0* a_worker) : run(a_run), worker(a_worker) {}

    virtual void Unk_00();  // 00, declared only

    ThreadFunction1345dd0 run;     // 08
    Worker1345dd0*        worker;  // 10
};
static_assert(sizeof(ThreadTask1347f50) == 0x18, "ThreadTask1347f50 size");

// A value that may be absent. The merged Optional_1297da0 replaces a value through a function of its own, which is not called here.
template <class T>
class Optional1347f50
{
public:
    // Replaces the value, or makes it when there is none yet.
    Optional1347f50& operator=(const T& a_value)
    {
        if (!hasValue) {
            ::new (static_cast<void*>(&value)) T(a_value);
            hasValue = true;
        } else {
            value = a_value;
        }
        return *this;
    }

private:
    union
    {
        T value;  // 00, only valid while hasValue is set
    };
    bool hasValue;  // after the value
};
static_assert(sizeof(Optional1347f50<std::uint32_t>) == 8, "the number and its flag");

// One element of the pool. A partial view; the merged Item_1347e80 has other members of it.
struct Worker1345dd0
{
    std::uint8_t                   unk0000[0x844C];  // 0000
    Optional1347f50<std::uint32_t> threadId;         // 844C
    std::uint8_t                   unk8454[0x244];   // 8454
};
static_assert(offsetof(Worker1345dd0, threadId) == 0x844C, "Worker1345dd0::threadId offset");
static_assert(sizeof(Worker1345dd0) == 0x8698, "Worker1345dd0 size");

// What is kept of a thread that was started.
struct StartedThread1345dd0
{
    // Makes the task and starts a thread for it.
    // NOTE: original does not check that there was room for the task.
    void Start(ThreadFunction1345dd0 a_run, Worker1345dd0* a_worker, const char* a_name, std::uint32_t a_number, const char* a_text)
    {
        void* memory = g_allocator3356368.acquire(sizeof(ThreadTask1347f50));
        task = new (memory) ThreadTask1347f50(a_run, a_worker);
        unk08 = 0;
        id = 0;
        handle = Launch1385700(a_name, a_number, a_text);
    }

    std::uint64_t Launch1385700(const char* a_name, std::uint32_t a_number, const char* a_text);  // callee at 0x1385700

    ThreadTask1347f50* task;    // 00
    std::uint64_t      unk08;   // 08
    std::uint32_t      id;      // 10
    std::uint64_t      handle;  // 18
};
static_assert(sizeof(StartedThread1345dd0) == 0x20, "StartedThread1345dd0 size");
