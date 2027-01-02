// Source exposure: mixed (the pinned image listing and its run-time type information; CrashLogger PDB names and layout; community headers; the public Fallout 4 sibling decompilation).
// Code origin: the free list, its allocation and the push are adapted from the public Fallout 4 sibling and checked against the pinned image listing; names as labelled below
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_142740000_e_f4.cpp:252
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_142740000_e_f4.cpp:260
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_142740000_e_f4.cpp:272
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_141370000_9_o2.cpp:674
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_141370000_9_o2.cpp:692
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_141380000_1_o2.cpp:663
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_142760000_4_o2.cpp:457
// Adapted bodies: BSTFreeList::Lock, BSTFreeList::Unlock, BSTFreeList::Allocate, BSTFreeListElem::ConstructElem and BSTCommonLLMessageQueue::DoTryPush, from the f4_decomp sibling (CC0-1.0); the destructor of BSTSmartPointer runs through the included header, whose own lines credit it
// BSTCommonLLMessageQueue, BSTSmartPointer, DelayFunctorPtr, freeList, head, tail, DoTryPush, a_message: from the included BSTCommonLLMessageQueue_9ec440.h, labelled there
// BSTFreeList, BSTFreeListElem, BSTFreeListElem::elem, BSTFreeListElem::next, BSTFreeList::lock, BSTFreeList::free: CRASHLOGGER_PDB(59818@2026.10.24)
// BSTFreeList::Lock, BSTFreeList::Unlock, BSTFreeList::Allocate, BSTFreeListElem::ConstructElem, the body of BSTCommonLLMessageQueue::DoTryPush: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0)
// a_elem, a_value, found, pushed: GUESS(low)
#pragma once

#include <intrin.h>
#include <new>

#include "BSTCommonLLMessageQueue_9ec440.h"

// One entry of a free list.
template <class T>
struct BSTFreeListElem
{
    // Builds the element, whose memory holds no object yet, as a copy of a_value.
    void ConstructElem(T a_value) { ::new (&elem) T(a_value); }

    T                elem;  // 00
    BSTFreeListElem* next;  // 08
};

// The unused entries, a chain behind a lock that is one word long.
template <class T>
class BSTFreeList
{
public:
    virtual ~BSTFreeList();  // 00

    // Waits for the lock of the list.
    void Lock()
    {
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {  // atomic: spins until no other thread holds the lock
        }
        _mm_mfence();  // full memory barrier: the list is read only after the lock was taken
    }

    // Gives the lock back.
    void Unlock()
    {
        _mm_mfence();                              // full memory barrier: the list is finished before the lock is released
        _InterlockedCompareExchange(&lock, 0, 1);  // atomic: frees the lock word only if it is still set
    }

    // Takes the first unused entry and builds a_value in it; false, and no entry, when there is none.
    bool Allocate(BSTFreeListElem<T>*& a_elem, T a_value)
    {
        bool found;
        Lock();
        if (free) {
            a_elem = free;
            free = a_elem->next;
            a_elem->next = nullptr;
            found = true;
        } else {
            found = false;
            a_elem = nullptr;
        }
        Unlock();

        if (found) {
            a_elem->ConstructElem(a_value);
            return true;
        }
        return false;
    }

    long                lock;  // 08
    BSTFreeListElem<T>* free;  // 10
};

// Puts a message at the end of the queue; false without a free list or an unused entry. The caller holds the lock of the queue.
template <class T>
bool BSTCommonLLMessageQueue<T>::DoTryPush(const T& a_message)
{
    bool pushed = false;
    if (freeList) {
        BSTFreeListElem<T>* elem;
        if (freeList->Allocate(elem, a_message)) {
            if (!head) {
                tail = &head;
            }
            *tail = elem;
            elem->next = nullptr;
            tail = &elem->next;
            pushed = true;
        }
    }
    return pushed;
}
