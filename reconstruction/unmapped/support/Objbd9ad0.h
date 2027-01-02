// Source exposure: mixed (the pinned image listing; through the included headers: community headers, run-time type information, CrashLogger PDB names, 2013 map names and the sibling decompilations named there).
// Code origin: original reconstruction from the pinned image listing; the constructor of the lock guard is that of a merged unit, see Adapted bodies.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Adapted bodies: BSSpinLockGuard::BSSpinLockGuard from the merged bscore/BSSpinLockGuard_199fa0.cpp, which adapts CharmedBaryon/CommonLibSSE-NG@b93280e src/RE/B/BSAtomic.cpp (MIT)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140870000_b_f4.cpp:24 resembles BSTSmartPointer::BSTSmartPointer (found by the origin check; not opened; nothing was adapted from it; CC0-1.0)
// BSTSmartPointer::BSTSmartPointer: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// operator==: GUESS(low)
// BSSpinLockGuard: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// Objbd9ad0, AddGraph, FixedListbd9ad0, IsFull, Contains, kLocalGraphs, count, items, found, unk000, lock, graphs, overflow, graphLock, a_graph, a_item, a_count, a_lhs, a_rhs, a_lock, i, writeGuard, graph, spinGuard: GUESS(low)
// BSReadWriteLock, BSWriteLockGuard, BSSpinLock, BSTArray, BSTArrayHeapAllocator, BSTSmartPointer, BShkbAnimationGraph: from the included headers, labelled there
#pragma once

#include <cstddef>
#include <cstdint>

#include "bscore/BSReadWriteLock.h"
#include "bscore/BSSpinLockGuard_199fa0.h"
#include "bscore/BSTArray_ce0a20.h"
#include "bscore/BSTSmartPointer_8f9eb0.h"
#include "gamebryo/nianimation/BShkbAnimationGraph_bd2ff0.h"

// Takes a reference to the other pointer's object, if there is one.
template <class T>
inline BSTSmartPointer<T>::BSTSmartPointer(const BSTSmartPointer& a_rhs) : ptr(a_rhs.ptr)
{
    if (ptr) {
        ptr->IncRef();
    }
}

// Whether two pointers hold the same object.
template <class T>
inline bool operator==(const BSTSmartPointer<T>& a_lhs, const BSTSmartPointer<T>& a_rhs)
{
    return a_lhs.ptr == a_rhs.ptr;
}

// A list with room for N elements, stored in place. The callers keep to that number.
template <class T, std::uint32_t N>
class FixedListbd9ad0
{
public:
    bool IsFull() const { return count >= N; }

    // Whether one of the first a_count elements equals a_item.
    bool Contains(const T& a_item, std::uint32_t a_count) const
    {
        bool found = false;
        for (std::uint32_t i = 0; i < a_count && !found; ++i) {
            found = items[i] == a_item;
        }
        return found;
    }

    std::uint32_t count;     // 00
    T             items[N];  // 08
};

// Takes the lock for the length of a scope. The constructor is an inline one, which the included header only declares; its own body is
// compared at 0x199fa0. It has to be in view here: with the declaration alone this unit does not agree with the image.
// noexcept: as in the included header; taking a spin lock only spins and yields, so it cannot throw
// noinline: own body at 0x199fa0, compared in bscore/BSSpinLockGuard_199fa0.cpp; the image calls it out of line
__declspec(noinline) inline BSSpinLockGuard::BSSpinLockGuard(BSSpinLock& a_lock) noexcept : _lock(&a_lock)
{
    _lock->Lock();
}

// guess: a collection of animation graphs for a later step. Nothing ties the class to a name.
class Objbd9ad0
{
public:
    // The number of graphs that the list in place holds.
    static constexpr std::uint32_t kLocalGraphs = 30;

    // Adds a graph that the list in use does not hold yet. The overflow array is in use while the list in place is full.
    void AddGraph(BShkbAnimationGraph* a_graph);  // compared: 0xbd9ad0

    std::uint64_t unk000;  // 000
    BSReadWriteLock lock;  // 008
    FixedListbd9ad0<BSTSmartPointer<BShkbAnimationGraph>, kLocalGraphs> graphs;  // 010
    BSTArray<BSTSmartPointer<BShkbAnimationGraph>, BSTArrayHeapAllocator> overflow;  // 108
    BSSpinLock graphLock;  // 120
};
static_assert(offsetof(Objbd9ad0, graphs) == 0x10, "Objbd9ad0::graphs offset");
static_assert(offsetof(Objbd9ad0, overflow) == 0x108, "Objbd9ad0::overflow offset");
static_assert(offsetof(Objbd9ad0, graphLock) == 0x120, "Objbd9ad0::graphLock offset");
