// Source exposure: mixed (the public Fallout 4 sibling decompilation; community headers; the pinned image listing; through bscore/BSScrapArray_109bec0.h also CrashLogger PDB names and run-time type information).
// Code origin: declarations follow the cited sibling; offsets and calls come from the pinned image listing.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140330000_f_f4.cpp:273
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4global/f4g_1404bbf70.cpp:14 (UnsignedInt, through the merged skyrim/ai/BGSProcedureTreeRandomExecState_48c7b0.h)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4global/f4g_140e2d300.cpp:140 resembles TESObjectCELL::IsInterior (found by the origin check; not opened; nothing was adapted from it; CC0-1.0)
// Sibling source: momusdigital/f3_decomp@f5bac1b5 src/f3staging/f3blk_004c0000_o2.cpp:14898 resembles TESObjectCELL::IsInterior (found by the origin check; not opened; nothing was adapted from it; CC0-1.0)
// Adapted bodies: TESObjectCELL::IsInterior from the first file above, BSRandom::UnsignedInt and GetGenerator from the merged header that the second line names (CC0-1.0)
// TESObjectDOOR, TESForm, TESObjectREFR, TESObjectCELL, TESWorldSpace, PlayerCharacter: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); only the members used here
// randomTeleports, parentCell, cellFlags, CellFlag, kIsInteriorCell: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// GetWorldSpace: COMMUNITY(meh321/AddressLibraryDatabase@0379cb6, permission); as in skyrim_shared/refs/TESObjectREFR.h
// FindRandomTeleportTarget, PickRandomTeleportDoorInSpace, IsInterior, GetLastSpaceForDoor, SetLastSpaceForDoor, BSRandom, UnsignedInt, auiMax: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0)
// BSRandom::Generator, GetGenerator, kGeneratorValues, unk000, values, position, seeded: GUESS(low); as in skyrim/ai/BGSProcedureTreeRandomExecState_48c7b0.h
// g_player3230778, a_startDoor, a_arg2, a_source, a_destination, a_lastDoor, a_door, a_space, unk00, unk20, unk68: GUESS(low)
// BSScrapArray, BSTArray: from the included header, labelled there
#pragma once

#include <cstddef>
#include <cstdint>

#include "bscore/BSScrapArray_109bec0.h"

class TESForm
{
public:
    std::uint64_t unk00[4];  // 00
};
static_assert(sizeof(TESForm) == 0x20, "TESForm size");

class TESObjectDOOR;
class TESObjectREFR;

class TESWorldSpace : public TESForm
{
};

class TESObjectCELL : public TESForm
{
public:
    enum CellFlag : std::uint8_t
    {
        kIsInteriorCell = 1 << 0
    };

    bool IsInterior() const { return (cellFlags & kIsInteriorCell) != 0; }

    // Picks a door that leads from one space to the other; also hands out the last door it saw.
    static TESObjectREFR* PickRandomTeleportDoorInSpace(TESForm* a_source, TESForm* a_destination, TESObjectREFR** a_lastDoor);  // callee at 0x2c0aa0

    std::uint64_t unk20[4];   // 20
    std::uint8_t  cellFlags;  // 40
};
static_assert(offsetof(TESObjectCELL, cellFlags) == 0x40, "TESObjectCELL::cellFlags offset");

class TESObjectREFR : public TESForm
{
public:
    TESWorldSpace* GetWorldSpace() const;  // callee at 0x2f3e00

    std::uint64_t  unk20[8];    // 20
    TESObjectCELL* parentCell;  // 60
};
static_assert(offsetof(TESObjectREFR, parentCell) == 0x60, "TESObjectREFR::parentCell offset");

class PlayerCharacter
{
public:
    // The place in its list of the space that a door last led to; 0xFF without one.
    std::uint8_t GetLastSpaceForDoor(const TESObjectDOOR* a_door) const;                 // callee at 0x7557c0
    void         SetLastSpaceForDoor(const TESObjectDOOR* a_door, std::uint8_t a_space);  // callee at 0x755860
};

extern PlayerCharacter* g_player3230778;  // data at 0x3230778

namespace BSRandom
{
    // The generator keeps this many values.
    constexpr std::uint32_t kGeneratorValues = 624;

    // A random number generator that seeds itself when it is first asked for a number.
    class Generator
    {
    public:
        Generator();   // callee at 0xce4400
        ~Generator();  // callee at 0xce4430

        // A random number below auiMax.
        std::uint32_t UnsignedInt(std::uint32_t auiMax);  // callee at 0xce44e0

        std::uint32_t unk000;                    // 000
        std::uint32_t values[kGeneratorValues];  // 004
        std::uint32_t position;                  // 9C4
        bool          seeded;                    // 9C8
    };
    static_assert(offsetof(Generator, seeded) == 0x9C8, "Generator::seeded offset");

    // The generator that all callers share.
    inline Generator& GetGenerator()
    {
        static Generator generator;  // data at 0x219e810
        return generator;
    }

    // A random number below auiMax.
    inline std::uint32_t UnsignedInt(std::uint32_t auiMax)
    {
        return GetGenerator().UnsignedInt(auiMax);
    }
}

class TESObjectDOOR : public TESForm
{
public:
    TESObjectREFR* FindRandomTeleportTarget(TESObjectREFR* a_startDoor, TESObjectREFR* a_arg2);  // compared: 0x284d90

    std::uint64_t      unk20[19];        // 20
    BSTArray<TESForm*> randomTeleports;  // B8
};
static_assert(offsetof(TESObjectDOOR, randomTeleports) == 0xB8, "TESObjectDOOR::randomTeleports offset");
