// Source exposure: mixed (the pinned image listing and its run-time type information; community headers and CrashLogger PDB names through hkbHandIkDriver_afac10.h; merged units).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// hkbHandIkModifier: EXE_RTTI
// GetClassType, CalcContentStatistics, a_collector, a_class: from bshavok/hkbNode.h, labelled there
// Activate, Unk_03: from bshavok/hkbGenerator_bb1150.h, labelled there; only the slot, the parameter is read from the listing
// InternalHandData, internalHandsData: from bshavok/hkbHandIkModifier_b12620.h, labelled there
// hands, handle, a_finder, unk00, unk60: GUESS(low); offsets and sizes are from the listing, hands is named as in hkbHandIkDriverInfo
#pragma once

#include <cstddef>
#include <cstdint>

#include "bshavok/hkbHandIkDriver_afac10.h"

class hkClass;
class hkStatisticsCollector;

// Moves the hands of a character towards targets.
class hkbHandIkModifier : public hkbModifier
{
public:
    // The working data of one hand.
    struct InternalHandData
    {
        std::uint8_t unk00[0x30];  // 00
        hkbHandle    handle;       // 30, the place on the character that the hand is attached to
        std::uint8_t unk60[0x20];  // 60
    };
    static_assert(sizeof(InternalHandData) == 0x80, "hkbHandIkModifier::InternalHandData size");

    hkbHandIkModifier();
    ~hkbHandIkModifier() override;  // 00

    virtual const hkClass* GetClassType() const;                                                           // 01
    virtual void CalcContentStatistics(hkStatisticsCollector* a_collector, const hkClass* a_class) const;  // 02
    virtual void Unk_03();                                                                                 // 03
    virtual void Activate(NodeFinder_b1eb60& a_finder);                                                    // 04, compared: 0xb11580

    hkArray<hkbHandIkDriverInfo::Hand> hands;              // 50
    std::uint8_t                       unk60;              // 60
    hkArray<InternalHandData>          internalHandsData;  // 68
};
static_assert(offsetof(hkbHandIkModifier, internalHandsData) == 0x68, "hkbHandIkModifier::internalHandsData offset");
static_assert(sizeof(hkbHandIkModifier) == 0x78, "hkbHandIkModifier size");
