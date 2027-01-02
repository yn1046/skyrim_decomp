// Source exposure: binary-analysis (the pinned image listing only).
// Code origin: original reconstruction from the pinned image listing
// SPDX-License-Identifier: CC0-1.0
// Function313650, VisitBucket_313650, VisitResult_313650, kStop, kContinue, FormBase_313650, HandleRefObject_313650, DeleteThis, IncRefCount, DecRefCount, Ref_313650, CheckA_2e66b0, CheckB_2e66e0, RefPtr_313650, RefArray_313650, MapEntry_313650, VisitorTarget_313650, Accept, Visitor_313650, RefMap_313650, Iterator, Advance, begin, end, formFlags, refCount, ptr, data, capacity, size, key, value, next, target, cur, entries, unk00, unk08, unk0C, unk14: GUESS(low) STANDIN
#pragma once

#include <cstddef>
#include <cstdint>
#include <intrin.h>

enum class VisitResult_313650 : std::uint32_t
{
    kStop = 0,
    kContinue = 1
};

struct FormBase_313650
{
    virtual ~FormBase_313650();

    std::uint8_t unk08[0x08];   // 0x08
    std::uint32_t formFlags;    // 0x10
    std::uint8_t unk14[0x0C];   // 0x14
};
static_assert(sizeof(FormBase_313650) == 0x20, "FormBase_313650 size");

struct HandleRefObject_313650
{
    virtual ~HandleRefObject_313650();
    virtual void DeleteThis();

    long refCount;

    void IncRefCount()
    {
        // Atomic reference-count increment on shared handle object.
        _InterlockedIncrement(&refCount);
    }

    void DecRefCount()
    {
        // Atomic reference-count decrement on shared handle object.
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
        {
            DeleteThis();
        }
    }
};

struct Ref_313650 : FormBase_313650, HandleRefObject_313650
{
    bool CheckA_2e66b0();  // external: 0x2e66b0
    bool CheckB_2e66e0();  // external: 0x2e66e0
};

struct RefPtr_313650
{
    Ref_313650* ptr;

    RefPtr_313650(const RefPtr_313650& other)
    {
        Ref_313650* p = other.ptr;
        if (p != nullptr)
        {
            p->IncRefCount();
        }
        ptr = p;
    }

    ~RefPtr_313650()
    {
        if (ptr != nullptr)
        {
            ptr->DecRefCount();
        }
    }
};

struct RefArray_313650
{
    RefPtr_313650* data;       // 0x00
    std::uint32_t capacity;    // 0x08
    std::uint32_t unk0C;       // 0x0C
    std::uint32_t size;        // 0x10
};

struct MapEntry_313650
{
    std::uint64_t key;         // 0x00
    RefArray_313650* value;    // 0x08
    MapEntry_313650* next;     // 0x10
};
static_assert(sizeof(MapEntry_313650) == 0x18, "MapEntry_313650 size");

struct VisitorTarget_313650
{
    bool Accept(Ref_313650* ref);  // external: 0x314630
};

struct Visitor_313650
{
    VisitorTarget_313650* target;
};

struct RefMap_313650
{
    struct Iterator
    {
        MapEntry_313650* cur;
        MapEntry_313650* end;

        Iterator(MapEntry_313650* start, MapEntry_313650* stop) : cur(start), end(stop) {}

        void Advance()
        {
            do
            {
                cur += 1;
            } while (cur < end && cur->next == nullptr);
        }

        bool operator!=(const Iterator& rhs) const { return cur != rhs.cur; }
        MapEntry_313650* operator->() const { return cur; }
    };

    std::uint32_t unk00;       // 0x00
    std::uint32_t capacity;    // 0x04
    std::uint8_t unk08[0x18];  // 0x08
    MapEntry_313650* entries;  // 0x20

    Iterator begin() const
    {
        MapEntry_313650* entry = nullptr;
        MapEntry_313650* last = nullptr;
        if (entries != nullptr)
        {
            last = entries + capacity;
            bool found = false;
            entry = entries;
            while (!found && entry < last)
            {
                if (entry->next != nullptr)
                {
                    found = true;
                }
                else
                {
                    ++entry;
                }
            }
        }
        return Iterator(entry, last);
    }

    Iterator end() const
    {
        MapEntry_313650* const last = entries ? entries + capacity : nullptr;
        return Iterator(last, last);
    }
};

VisitResult_313650 Function313650(RefMap_313650* map, Visitor_313650* visitor);  // compared: 0x313650
