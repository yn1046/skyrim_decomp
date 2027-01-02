// Source exposure: mixed (the pinned image listing; CrashLogger PDB names and type names through the included headers).
// Code origin: original reconstruction from the pinned image listing; JsonText_1389c40 move-assignment pattern follows unmapped/support/FreeFunction_1327ae0.h.
// SPDX-License-Identifier: CC0-1.0
// FixedU16Array_1389c40, Entry_1389c40, EntryList_1389c40, ToValue_1389c40, JsonText_1389c40: GUESS(low) STANDIN
// g_key1_1afe610, g_key2_1afe620, g_key3_184215c, g_key4_18443f4: GUESS(low)
// BeginRootArray_1300d00, BeginObjectInArray_1301190, AddUint16Element_1389a40, Function1389c40: GUESS(low)
// heap, count, inlineData, begin, end, field00, field02, unk04, arrayA, arrayB, data, block, length, room, Get: GUESS(low)
// JsonWriter1300540, EmptyText139e8f0, bnet::impl::StdAllocator: from the included headers, labelled there
#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

#include "EmptyText139e8f0.h"
#include "JsonWriter1300540.h"
#include "StdAllocator.h"

extern const char g_key1_1afe610[];
extern const char g_key2_1afe620[];
extern const char g_key3_184215c[];
extern const char g_key4_18443f4[];

void BeginRootArray_1300d00(JsonWriter1300540* a_writer);                          // callee: 0x1300d00
void BeginObjectInArray_1301190(JsonWriter1300540* a_writer);                      // callee: 0x1301190
void AddUint16Element_1389a40(JsonWriter1300540* a_writer, std::uint16_t a_value); // callee: 0x1389a40

struct ToValue_1389c40
{
    explicit ToValue_1389c40(std::int32_t a_value);  // callee: 0x12fff60

    const char* Get() const { return block.capacity() > 0 ? block.data() : room; }

    std::vector<char, bnet::impl::StdAllocator<char>> block;        // 00
    std::size_t                                       length;       // 18
    char                                              room[0x708];  // 20
};
static_assert(sizeof(ToValue_1389c40) == 0x728, "ToValue_1389c40 size");

class JsonText_1389c40 : public EmptyText139e8f0<0x708>
{
public:
    explicit JsonText_1389c40(std::int32_t a_value)
    {
        *this = ToValue_1389c40(a_value);
    }

    const char* Get() const { return block.capacity() > 0 ? block.data() : room; }

    // noexcept: (1) writer and JsonText_1389c40 cleanups are live at this call;
    // (2) later calls (Append, ToValue_1389c40, AddUint16Element_1389a40) require EH state entries;
    // (3) 0x1328600 only moves/copies into the inline buffer or transfers ownership and cannot throw
    // (matching FreeFunction_1327ae0.h).
    JsonText_1389c40& operator=(ToValue_1389c40&& a_text) noexcept;  // callee: 0x1328600
};
static_assert(sizeof(JsonText_1389c40) == 0x728, "JsonText_1389c40 size");

struct FixedU16Array_1389c40
{
    const std::uint16_t* begin() const { return !heap.empty() ? heap.data() : inlineData; }
    const std::uint16_t* end() const
    {
        if (!heap.empty()) {
            return heap.data() + count;
        }
        return inlineData + count;
    }

    std::vector<std::uint16_t, bnet::impl::StdAllocator<std::uint16_t>> heap;           // 00
    std::size_t                                                         count;          // 18
    std::uint16_t                                                       inlineData[8];  // 20
};
static_assert(sizeof(FixedU16Array_1389c40) == 0x30, "FixedU16Array_1389c40 size");

struct Entry_1389c40
{
    std::uint16_t         field00;  // 00
    std::uint16_t         field02;  // 02
    std::uint32_t         unk04;    // 04
    FixedU16Array_1389c40 arrayA;   // 08
    FixedU16Array_1389c40 arrayB;   // 38
};
static_assert(sizeof(Entry_1389c40) == 0x68, "Entry_1389c40 size");

struct EntryList_1389c40
{
    const Entry_1389c40* data;   // 00
    std::size_t          count;  // 08
};

JsonWriter1300540 Function1389c40(const EntryList_1389c40* a_list);  // compared: 0x1389c40
