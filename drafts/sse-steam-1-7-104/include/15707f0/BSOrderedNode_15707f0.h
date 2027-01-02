// Source exposure: mixed (community headers; sibling sources through the included shared header; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; the class views follow the community headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// BSOrderedNode: EXE_RTTI
// NiAVObject, BSNiNode, NiBound: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); partial views, only the members the function uses
// world, worldBound, flags, center, radius, orderedBound, useStaticBound: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// BSOrderedNode::Function15707f0, NiBound::Update, a_bound, a_transform, NiAVObject::GetFlag, a_bit, kFixedBoundBit, unk00, unk0B0, unk0F8: GUESS(low)
// Partial declaration of BSOrderedNode for this unit: units of its other functions still keep their own (open R1 work).
#pragma once

#include <cstddef>
#include <cstdint>

#include "../../../../reconstruction/gamebryo/nimain/NiTransform_3508d0.h"

// A bounding sphere.
struct NiBound
{
    // Takes the sphere that a_bound becomes under a_transform.
    void Update(const NiBound& a_bound, const NiTransform& a_transform)
    {
        center = a_transform.rotate * a_bound.center * a_transform.scale + a_transform.translate;
        radius = a_bound.radius * a_transform.scale;
    }

    NiPoint3 center;  // 00
    float    radius;  // 0C
};
static_assert(sizeof(NiBound) == 0x10, "NiBound size");

class NiAVObject
{
public:
    static constexpr std::uint32_t kFixedBoundBit = 13;

    bool GetFlag(std::uint32_t a_bit) const { return ((flags >> a_bit) & 1) != 0; }

    std::uint8_t  unk00[0x7C];   // 000
    NiTransform   world;         // 07C
    std::uint8_t  unk0B0[0x34];  // 0B0
    NiBound       worldBound;    // 0E4
    std::uint32_t flags;         // 0F4
    std::uint8_t  unk0F8[0x18];  // 0F8
};
static_assert(offsetof(NiAVObject, worldBound) == 0xE4, "NiAVObject::worldBound");
static_assert(sizeof(NiAVObject) == 0x110, "NiAVObject size");

class BSNiNode : public NiAVObject
{
public:
    std::uint8_t unk110[0x18];  // 110
};
static_assert(sizeof(BSNiNode) == 0x128, "BSNiNode size");

class BSOrderedNode : public BSNiNode
{
public:
    void Function15707f0();  // compared: 0x15707f0

    NiBound orderedBound;    // 128
    bool    useStaticBound;  // 138
};
static_assert(sizeof(BSOrderedNode) == 0x13C, "the members the function uses; the node itself is larger");
