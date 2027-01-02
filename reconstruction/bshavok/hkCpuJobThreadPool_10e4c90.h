// Source exposure: mixed (the Fallout: New Vegas sibling decompilation; merged units; CrashLogger PDB names; the pinned image listing).
// Code origin: adapted from momusdigital/fnv_decomp@2b07cb3e (CC0-1.0), checked against the pinned image.
// Sibling source: momusdigital/fnv_decomp@2b07cb3e src/havok/common/base/thread/job/threadpool/cpu/hkcpujobthreadpool.cpp:371
// SPDX-License-Identifier: CC0-1.0
// Havok code was built with Visual Studio 2015 Update 2, so the recipe of the unit names that compiler.
// hkCpuJobThreadPool: from bshavok/hkCpuJobThreadPool_10e4df0.h, labelled there
// hkCpuJobThreadPool::hkCpuJobThreadPool: CRASHLOGGER_PDB(59818@2026.10.24)
// hkCpuJobThreadPoolSettings, hardwareThreadIds, a_settings, hardware, numProcessors, worker: GUESS(low)
// numThreads, stackSize, timerBufferSize, threadName, index: GUESS(low); as in bshavok/hkCpuJobThreadPool_10e4df0.h
// HardwareInfo: GUESS(low); chosen for what the merged HkpObj_ab37d0 holds
// hkWorkerThreadFunc: SIBLING(momusdigital/fnv_decomp@2b07cb3e, CC0-1.0)
// WorkerEntry_10e52b0, a_worker: GUESS(low); as in the merged bshavok/hkCpuJobThreadPool_10e5130.h
#pragma once

#include <cstddef>
#include <cstdint>

#include "bshavok/HkpObj_ab37d0.h"
#include "bshavok/hkCpuJobThreadPool_10e4df0.h"

// How a new pool is set up.
struct hkCpuJobThreadPoolSettings
{
    std::int32_t          numThreads;         // 00
    std::int32_t          stackSize;          // 04
    std::int32_t          timerBufferSize;    // 08
    hkArray<std::int32_t> hardwareThreadIds;  // 10, empty or with a processor for every worker
    const char*           threadName;         // 20
};
static_assert(offsetof(hkCpuJobThreadPoolSettings, hardwareThreadIds) == 0x10, "hardwareThreadIds offset");
static_assert(offsetof(hkCpuJobThreadPoolSettings, threadName) == 0x20, "threadName offset");

// The merged type holds the number of processor cores of the machine.
using HardwareInfo = HkpObj_ab37d0;

// What each worker runs: it works on the queue each time it is woken, until it is told to stop.
std::uint32_t __stdcall WorkerEntry_10e52b0(void* a_worker);  // callee at 0x10e52b0

// The same function under the name that the sibling code has for it.
constexpr hkThread::StartRoutine hkWorkerThreadFunc = WorkerEntry_10e52b0;
