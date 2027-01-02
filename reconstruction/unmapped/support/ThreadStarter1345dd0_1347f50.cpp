// Source exposure: binary-analysis (the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; the start of one thread has the steps of the merged 0x13446c0 (unmapped/support/Owner13446c0_13446c0.cpp).
// SPDX-License-Identifier: CC0-1.0
// 0x1347f50 ThreadStarter1345dd0::Start
// CI hash: 0x1347f50 ?Start@ThreadStarter1345dd0@@QEAAPEAUStartedThread1345dd0@@_K@Z
// Adapted bodies: StartedThread1345dd0::Start, from Owner13446c0::Function13446c0 (unmapped/support/Owner13446c0_13446c0.cpp) of this project
#include "ThreadStarter1345dd0_1347f50.h"

// Starts a_count threads, each for one element of the pool, and returns what it keeps of them; null without a pool, or when the last thread would be more than one element past the end of it.
// BUG: the test is off by one: it lets the last thread have the place just after the last element.
// BUG: the places in the returned array are counted from the first element of the pool, not from firstIndex.
StartedThread1345dd0* ThreadStarter1345dd0::Start(std::size_t a_count)
{
    if (!pool || a_count - 1 + firstIndex > pool->count) {
        return nullptr;
    }

    StartedThread1345dd0* threads = static_cast<StartedThread1345dd0*>(g_allocator3356368.acquire(a_count * sizeof(StartedThread1345dd0)));
    for (std::size_t i = firstIndex; i < firstIndex + a_count; ++i) {
        Worker1345dd0* worker = &pool->workers[i];
        StartedThread1345dd0& thread = threads[i];
        thread.Start(run, worker, options.names.At(i), options.numbers.At(i), g_text1af1b70);

        pool->workers[i].threadId = thread.id;
    }
    return threads;
}
