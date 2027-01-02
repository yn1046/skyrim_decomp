// Source exposure: mixed (community declarations and sibling names through skyrim_shared/refs/BSPointerHandleLookup.h, labelled there; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; pointer handle lookup from BSPointerHandleLookup.h.
// SPDX-License-Identifier: CC0-1.0
// Adapted bodies: none
// BSHandleRefObject, NiPointer, BSPointerHandle, HandleManager17ebe0, BSPointerHandleSmartPointer: from skyrim_shared/refs/BSPointerHandleLookup.h, labelled there
// CrosshairPick_a67a50, Form_a67a50, Ref_a67a50, Actor_a67a50, NameHolder_a67a50, g_crosshairPick31e0b70, g_text19b2fe8, g_text19b2ff8, g_text18c16cc, StrCompare15a990c, Functiona67a50, unk00, unk08, unk1B, unk30, unk48, targetHandle, formType, baseForm, lifeStateFlags, text, a_unused, a_name, a_lhs, a_rhs: GUESS(low) STANDIN
// _stricmp: GUESS(low); the import at 0x17c91e8
#pragma once

#include <cstddef>
#include <cstdint>

#include "../../skyrim_shared/refs/BSPointerHandleLookup.h"

struct Form_a67a50
{
    virtual ~Form_a67a50();

    std::uint8_t unk08[0x12];  // 08
    std::uint8_t formType;     // 1A
    std::uint8_t unk1B[0x05];  // 1B
};
static_assert(offsetof(Form_a67a50, formType) == 0x1A, "Form_a67a50::formType offset");
static_assert(sizeof(Form_a67a50) == 0x20, "Form_a67a50 size");

struct Ref_a67a50 : Form_a67a50, BSHandleRefObject
{
    std::uint8_t unk30[0x10];  // 30
    Form_a67a50* baseForm;     // 40
};
static_assert(offsetof(Ref_a67a50, formType) == 0x1A, "Ref_a67a50::formType offset");
static_assert(offsetof(Ref_a67a50, baseForm) == 0x40, "Ref_a67a50::baseForm offset");

struct Actor_a67a50 : Ref_a67a50
{
    std::uint8_t  unk48[0x80];     // 48
    std::uint32_t lifeStateFlags;  // C8
};
static_assert(offsetof(Actor_a67a50, lifeStateFlags) == 0xC8, "Actor_a67a50::lifeStateFlags offset");

struct CrosshairPick_a67a50
{
    std::uint32_t                unk00;         // 00
    BSPointerHandle<Ref_a67a50>  targetHandle;  // 04
};
static_assert(offsetof(CrosshairPick_a67a50, targetHandle) == 0x04, "CrosshairPick_a67a50::targetHandle offset");

struct NameHolder_a67a50
{
    const char* text;  // 00
};

extern CrosshairPick_a67a50* g_crosshairPick31e0b70;  // 0x31e0b70
extern const char            g_text19b2fe8[];         // 0x19b2fe8
extern const char            g_text19b2ff8[];         // 0x19b2ff8
extern const char            g_text18c16cc[];         // 0x18c16cc

extern "C" int StrCompare15a990c(const char* a_lhs, const char* a_rhs);  // callee at 0x15a990c
extern "C" __declspec(dllimport) int _stricmp(const char* a_lhs, const char* a_rhs);  // import at 0x17c91e8

bool Functiona67a50(void* a_unused, const NameHolder_a67a50* a_name);  // compared: 0xa67a50
