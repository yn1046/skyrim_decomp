// Source exposure: mixed (pinned image listing; CrashLogger PDB names; community headers; sibling sources, cited for a resemblance only).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// TESObjectREFR, TESObjectREFR::sub_14027A490: CRASHLOGGER_PDB(59818@2026.10.24)
// Actor, kDeleted, kDisabled, IsDeleted, IsDisabled: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// Function675c30, kFormTypeActorCharacter, unk00, formFlags, unk14, formType, a_ref, a_checkState, result, actor: GUESS(low)
// Sibling source: momusdigital/f3_decomp@f5bac1b5 src/f3staging/f3blk_00740000_o2.cpp:94989 resembles TESObjectREFR::IsDeleted (found by the origin check; not opened; nothing was adapted from it; CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_1403c0000_4_f4.cpp:139 resembles TESObjectREFR::IsDeleted (found by the origin check; not opened; nothing was adapted from it; CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140020000_a_f4.cpp:40 resembles TESObjectREFR::IsDisabled (found by the origin check; not opened; nothing was adapted from it; CC0-1.0)
// Community source: TESObjectREFR::IsDisabled resembles CharmedBaryon/CommonLibSSE-NG@b93280e src/RE/T/TESObjectREFR.cpp:656 (found by the origin check; not opened; nothing was adapted from it; MIT)
#pragma once

#include <cstdint>
#include <cstddef>

// The form type of an actor.
constexpr std::uint8_t kFormTypeActorCharacter = 0x3E;

class TESObjectREFR
{
public:
    static constexpr std::uint32_t kDeleted = 1 << 5;
    static constexpr std::uint32_t kDisabled = 1 << 11;

    // Whether the reference is marked as deleted.
    bool IsDeleted() const { return (formFlags & kDeleted) != 0; }
    // Whether the reference is marked as disabled.
    bool IsDisabled() const { return (formFlags & kDisabled) != 0; }

    static bool sub_14027A490(const TESObjectREFR* a_ref, bool a_checkState);  // compared: 0x2d42f0

    std::uint8_t unk00[0x10];   // 00
    std::uint32_t formFlags;  // 10
    std::uint8_t unk14[0x06];   // 14
    std::uint8_t formType;    // 1A
};
static_assert(offsetof(TESObjectREFR, formType) == 0x1A, "TESObjectREFR::formType offset");

// A reference that acts.
class Actor : public TESObjectREFR
{
public:
    bool Function675c30() const;  // callee at 0x675c30
};
