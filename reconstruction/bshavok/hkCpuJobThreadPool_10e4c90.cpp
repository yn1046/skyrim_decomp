// Source exposure: mixed (the Fallout: New Vegas sibling decompilation; merged units; CrashLogger PDB names; the pinned image listing).
// Code origin: adapted from momusdigital/fnv_decomp@2b07cb3e (CC0-1.0), checked against the pinned image.
// Sibling source: momusdigital/fnv_decomp@2b07cb3e src/havok/common/base/thread/job/threadpool/cpu/hkcpujobthreadpool.cpp:371
// SPDX-License-Identifier: CC0-1.0
// Recipe: reconstruction/recipes/msvc-19.00.23918-o2-noeh-root-includes.json
// 0x10e4c90 hkCpuJobThreadPool::ctor
// Adapted bodies: hkCpuJobThreadPool::hkCpuJobThreadPool
#include "hkCpuJobThreadPool_10e4c90.h"

// Starts the workers of the pool, each on the processor the settings name or, without a list, on the processors in turn.
hkCpuJobThreadPool::hkCpuJobThreadPool(const hkCpuJobThreadPoolSettings& a_settings)
{
    shared.isRunning = false;
    shared.threadName = a_settings.threadName;
    shared.stackSize = a_settings.stackSize;
    shared.timerBufferSize = a_settings.timerBufferSize;

    // The last place in the array of workers is never used; SetNumThreads has the same limit.
    std::int32_t numThreads = a_settings.numThreads;
    if (numThreads >= kMaxWorkerThreads) {
        numThreads = kMaxWorkerThreads - 1;
    }
    shared.numThreads = numThreads;

    // Without a list of processors, the workers take the processor cores of the machine in turn.
    HardwareInfo hardware;
    hardware.DetectHardwareThreads();
    const std::int32_t numProcessors = hardware.numThreads;

    for (std::int32_t i = 0; i < numThreads; i++) {
        WorkerThreadData& worker = workerThreads[i];
        worker.shared = &shared;
        const std::int32_t index = i + 1;
        worker.index = index;
        worker.timerStart = nullptr;
        worker.timerEnd = nullptr;
        worker.isKilled = false;
        worker.clearTimers = false;
        // The caller gives either no list or a list with a processor for every worker.
        if (a_settings.hardwareThreadIds._size > 0) {
            worker.processor = a_settings.hardwareThreadIds._data[i];
        } else {
            worker.processor = index % numProcessors;
        }
        worker.thread.Start(hkWorkerThreadFunc, &worker, shared.threadName, shared.stackSize);
    }

    // The new workers wait until they are woken for a queue, so no job has run yet. From here on, reference counts change
    // under a lock, because jobs on different threads may share objects.
    setLockMode(kLockModeLocked);
}
