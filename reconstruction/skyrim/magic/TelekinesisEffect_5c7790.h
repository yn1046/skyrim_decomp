// Source exposure: mixed (the public Fallout 4 decompilation f4_decomp; community headers; CrashLogger PDB names and merged headers of this repository; the pinned image listing).
// Code origin: declarations follow the community headers and the cited sibling file; offsets come from the pinned image listing.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Adapted bodies: TelekinesisEffect::GetCasterActor, from the cited sibling file (CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140c80000_9_f4_mbsuntypedpointerhandle-hkmaskalign-hkvolatile-hkmasktocmpfdat142d33890-nipoint3copy-nipoint3ops-nipoint3.cpp:1377
// TelekinesisEffect, caster, grabbedObject, unkA4, unkA8, unkA9, bhkMouseSpringAction, referencedObject: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); partial views
// CreateSpring, GetCasterActor: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0)
// hkpMouseSpringAction: EXE_RTTI; partial view
// hkVector4, quad: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); partial view
// HandleManager18ff80, value_type, a_handle, a_out, ObjectPointer, ActorPointer, mousePosition, unk00, unk38: GUESS(low)
// Actor, NiPoint3, PlayerCharacter, TESObjectREFR, BSPointerHandle, NiPointer, BSPointerHandleLookup, BSPointerHandleSmartPointer, BSPointerHandleManagerInterface: from the included headers, labelled there
#pragma once

#include <intrin.h>

#include "skyrim_shared/actors/PlayerCharacter_741580.h"

struct hkVector4
{
    __m128 quad;  // 00
};

// A spring of the physics engine that draws a body to a point.
class hkpMouseSpringAction
{
public:
    std::uint8_t unk00[0x50];    // 00
    hkVector4    mousePosition;  // 50; where the body is drawn to, in units of the physics engine
};
static_assert(offsetof(hkpMouseSpringAction, mousePosition) == 0x50, "hkpMouseSpringAction::mousePosition offset");

// The game's holder of such a spring.
class bhkMouseSpringAction
{
public:
    std::uint8_t          unk00[0x10];       // 00
    hkpMouseSpringAction* referencedObject;  // 10
};
static_assert(offsetof(bhkMouseSpringAction, referencedObject) == 0x10, "bhkMouseSpringAction::referencedObject offset");

// Looks objects up through 0x18ff80, a copy of the lookup of its own.
template <class T>
class HandleManager18ff80
{
public:
    using value_type = T;

    // noinline: own body at 0x18ff80; the image calls it out of line from 0x5c7790
    __declspec(noinline) static bool GetSmartPointer(const BSPointerHandle<T>& a_handle, NiPointer<T>& a_out)
    {
        return BSPointerHandleLookup::Lookup(a_handle, a_out);
    }
};

using ObjectPointer = BSPointerHandleSmartPointer<HandleManager18ff80<TESObjectREFR>>;
using ActorPointer = BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor>>;

// A spell that lets its caster hold an object at a distance.
class TelekinesisEffect
{
public:
    bool CreateSpring();  // compared: 0x5c7790

    // The actor that the effect comes from, if he is still there.
    ActorPointer GetCasterActor() const
    {
        const BSPointerHandle<Actor> handle = caster;
        return ActorPointer(handle);
    }

    std::uint8_t                   unk00[0x34];    // 00
    BSPointerHandle<Actor>         caster;         // 34
    std::uint8_t                   unk38[0x68];    // 38
    BSPointerHandle<TESObjectREFR> grabbedObject;  // A0
    std::uint32_t                  unkA4;          // A4
    bool                           unkA8;          // A8
    bool                           unkA9;          // A9
};
static_assert(offsetof(TelekinesisEffect, caster) == 0x34, "TelekinesisEffect::caster offset");
static_assert(offsetof(TelekinesisEffect, grabbedObject) == 0xA0, "TelekinesisEffect::grabbedObject offset");
static_assert(offsetof(TelekinesisEffect, unkA9) == 0xA9, "TelekinesisEffect::unkA9 offset");
