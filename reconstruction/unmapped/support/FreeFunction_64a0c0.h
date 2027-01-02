// Source exposure: binary-analysis (the pinned image listing only).
// Code origin: original reconstruction from the pinned image listing
// SPDX-License-Identifier: CC0-1.0
// Function64a0c0, Temp_64a0c0, Sub20_64a0c0, Sub48_64a0c0, kEmptyString_1b58020, Str_64a0c0, Item_64a0c0, Callback_64a0c0, VFunc0, VFunc1, Notify, ItemArray_64a0c0, Owner_64a0c0, g_manager_3210eb0, CopyField_ce7ac0, Submit_608d30, data, name00, name10, data20, data48, key60, flag78, flag79, capacity, size, callback, items, unk00, unk08, unk0C, unk18, unk68, unk7A, unkC8: GUESS(low) STANDIN
#pragma once

#include <cstddef>
#include <cstdint>

struct Temp_64a0c0
{
    std::uint8_t data[0x20];
};

struct Sub20_64a0c0
{
    std::uint8_t data[0x28];
};

struct Sub48_64a0c0
{
    std::uint8_t data[0x18];
};

extern const char kEmptyString_1b58020[];  // 0x1b58020

struct Str_64a0c0
{
    const char* data;

    const char* c_str() const { return data ? data : kEmptyString_1b58020; }
};

struct Item_64a0c0
{
    Str_64a0c0 name00;         // 0x00
    std::uint8_t unk08[0x08];  // 0x08
    Str_64a0c0 name10;         // 0x10
    std::uint8_t unk18[0x08];  // 0x18
    Sub20_64a0c0 data20;       // 0x20
    Sub48_64a0c0 data48;       // 0x48
    std::uint64_t key60;       // 0x60
    std::uint8_t unk68[0x10];  // 0x68
    bool flag78;               // 0x78
    bool flag79;               // 0x79
    std::uint8_t unk7A[0x06];  // 0x7A
};
static_assert(sizeof(Item_64a0c0) == 0x80, "Item_64a0c0 size");

struct Callback_64a0c0
{
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void Notify(std::uint32_t* status, const char** name);
};

struct ItemArray_64a0c0
{
    Item_64a0c0* data;          // 0x00
    std::uint32_t capacity;     // 0x08
    std::uint32_t unk0C;        // 0x0C
    std::uint32_t size;         // 0x10

    Item_64a0c0& operator[](std::uint32_t index) { return data[index]; }
};

struct Owner_64a0c0
{
    std::uint8_t unk00[0xC0];   // 0x00
    Callback_64a0c0* callback;  // 0xC0
    std::uint8_t unkC8[0x10];   // 0xC8
    ItemArray_64a0c0 items;     // 0xD8
};

extern void* g_manager_3210eb0;  // 0x3210eb0

void CopyField_ce7ac0(Temp_64a0c0* dst, const Sub48_64a0c0* src);  // external: 0xce7ac0
std::int32_t Submit_608d30(
    void* manager,
    void* arg2,
    Sub20_64a0c0* data20,
    Temp_64a0c0* temp,
    const char* name,
    bool flag);  // external: 0x608d30

std::uint32_t Function64a0c0(Owner_64a0c0* self, std::uint64_t key, void* arg2);  // compared: 0x64a0c0
