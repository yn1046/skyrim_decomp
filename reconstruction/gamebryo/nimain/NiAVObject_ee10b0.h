// Source exposure: mixed (community declarations; sibling sources through the included shared header; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; the class views follow the community headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4global/f4g_140dbd2f0.cpp:105 resembles NiAVObject::SetFlag (found by the origin check; nothing was adapted from it; CC0-1.0)
// NiAVObject, NiObjectNET: STANDIN EXE_RTTI; partial views, their other virtual functions are left out
// NiCollisionObject, NiNode, TESObjectREFR, NiPoint3, NiMatrix3, NiTransform, NiBound: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); partial views, only what the constructor uses
// name, controllers, extra, extraDataSize, maxSize, x, y, z, entry, rotate, translate, scale, center, radius, parent, parentIndex, collisionObject, local, world, previousWorld, worldBound, flags, userData, fadeAmount, lastUpdatedFrameCounter, a_rhs: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// kSelectiveUpdate, kSelectiveUpdateTransforms, kSelectiveUpdateController, kSelectiveUpdateRigid: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// lodMode, flags02, unk10A: CRASHLOGGER_PDB(59818@2026.10.24)
// NiTransform::MakeIdentity: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0); as in the merged skyrim_shared/refs/Projectile_7f8850.h
// radiusBits, unk2C, unk03C, kNoParentIndex, kFlag02Bit5, kFlag02Bit6, g_defaultBound331c4b8, SetFlag, a_mask, a_set: GUESS(low)
// NiObject, NiPointer, BSFixedString: from the included headers, labelled there
#pragma once

#include <cstddef>
#include <cstdint>

#include "bscore/BSFixedString.h"
#include "gamebryo/nimain/NiObject.h"
#include "gamebryo/nimain/NiPointer.h"

// The small types below are declared again because the constructor shows how each of their members starts, which the shared headers do not say.
class NiExtraData;
class NiTimeController;
class TESObjectREFR;

class NiCollisionObject : public NiObject
{
};

// Declared again: the shared NiObjectNET.h brings a pointer type without the cleanup that the collision object needs.
class NiObjectNET : public NiObject
{
public:
    NiObjectNET();            // callee at 0xeeb940
    ~NiObjectNET() override;  // 00, callee at 0xeeabc0

    BSFixedString     name;           // 10
    NiTimeController* controllers;    // 18
    NiExtraData**     extra;          // 20
    std::uint16_t     extraDataSize;  // 28
    std::uint16_t     maxSize;        // 2A
    std::uint32_t     unk2C;          // 2C
};
static_assert(sizeof(NiObjectNET) == 0x30, "NiObjectNET size");

class NiPoint3
{
public:
    // The origin.
    NiPoint3() : x(0.0f), y(0.0f), z(0.0f) {}
    // Copies the point part by part.
    NiPoint3(const NiPoint3& a_rhs) : x(a_rhs.x), y(a_rhs.y), z(a_rhs.z) {}

    float x;  // 00
    float y;  // 04
    float z;  // 08
};

class NiMatrix3
{
public:
    float entry[3][3];  // 00
};

class NiTransform
{
public:
    // Only the translation gets a value; the rest is left as it is.
    NiTransform() {}

    void MakeIdentity();  // callee at 0xef5b60

    NiMatrix3 rotate;     // 00
    NiPoint3  translate;  // 24
    float     scale;      // 30
};
static_assert(sizeof(NiTransform) == 0x34, "NiTransform size");

class NiBound
{
public:
    NiPoint3 center;  // 00
    union
    {
        float        radius;      // 0C
        std::int32_t radiusBits;  // 0C, the same four bytes as a whole number; a copied bound carries them over in that form
    };
};
static_assert(sizeof(NiBound) == 0x10, "NiBound size");

extern const NiBound g_defaultBound331c4b8;  // data at 0x331c4b8

// Declared again: the constructor needs member types that start themselves, which the shared NiAVObject.h does not have.
class NiAVObject : public NiObjectNET
{
public:
    enum : std::uint32_t
    {
        kSelectiveUpdate = 1 << 1,
        kSelectiveUpdateTransforms = 1 << 2,
        kSelectiveUpdateController = 1 << 3,
        kSelectiveUpdateRigid = 1 << 4
    };
    static constexpr std::uint8_t  kFlag02Bit5 = 1 << 5;
    static constexpr std::uint8_t  kFlag02Bit6 = 1 << 6;
    static constexpr std::uint32_t kNoParentIndex = 0xFFFFFFFF;

    NiAVObject();            // compared: 0xee10b0
    ~NiAVObject() override;  // 00

    // Turns the flags of a mask on or off.
    void SetFlag(std::uint32_t a_mask, bool a_set)
    {
        if (a_set) {
            flags |= a_mask;
        } else {
            flags &= ~a_mask;
        }
    }

    NiNode*                      parent;                   // 030
    std::uint32_t                parentIndex;              // 038
    std::uint32_t                unk03C;                   // 03C
    NiPointer<NiCollisionObject> collisionObject;          // 040
    NiTransform                  local;                    // 048
    NiTransform                  world;                    // 07C
    NiTransform                  previousWorld;            // 0B0
    NiBound                      worldBound;               // 0E4
    std::uint32_t                flags;                    // 0F4
    TESObjectREFR*               userData;                 // 0F8
    float                        fadeAmount;               // 100
    std::uint32_t                lastUpdatedFrameCounter;  // 104
    std::uint8_t                 lodMode;                  // 108
    std::uint8_t                 flags02;                  // 109
    std::uint16_t                unk10A;                   // 10A
};
static_assert(sizeof(NiAVObject) == 0x110, "NiAVObject size");
