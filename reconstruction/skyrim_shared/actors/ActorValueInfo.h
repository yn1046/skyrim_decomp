// Source exposure: mixed (community declarations, CrashLogger PDB names, the pinned image listing and shared headers).
// Code origin: original reconstruction with layout and names from the community declarations below
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// ActorValueInfo::Load: CRASHLOGGER_PDB(59818@2026.10.24)
// Skill, useMult, offsetMult, improveMult, improveOffset, abbreviation, skill, perkTree, perkTreeWidth, unk110, unk114, unk124, enumName: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// TESForm, TESFullName, TESDescription, TESIcon: bases as in CommonLibSSE-NG, declared by TESObjectBOOK_280760.h and its includes
// ActorValueInfo, ActorValueInfo::~ActorValueInfo, ActorValueInfo::ClearData, ActorValueInfo::Load, ActorValueInfo::GetDefaultPath, ActorValueInfo::InitItemImpl: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// ActorValueInfo::sub_1403E3BD0: CRASHLOGGER_PDB(59818@2026.10.24)
// unk60, unkB0, unkB4, unkB8: GUESS(low)
#pragma once

#include <cstddef>
#include <cstdint>
#include "skyrim_shared/forms/TESObjectBOOK_280760.h"

class BGSSkillPerkTreeNode;

class ActorValueInfo :
    public TESForm,         // 00
    public TESFullName,     // 20
    public TESDescription,  // 30
    public TESIcon          // 40
{
public:
    struct Skill
    {
        float useMult;
        float offsetMult;
        float improveMult;
        float improveOffset;
    };

    virtual ~ActorValueInfo();  // 00
    virtual void ClearData();  // 05
    bool Load(TESFile* a_mod) override;  // 06, compared: 0x445d60
    virtual const char* GetDefaultPath() const;  // 06 on TESIcon, whose shared declaration omits this slot
    virtual void InitItemImpl();  // 13
    void sub_1403E3BD0(std::int32_t a_count, ...);  // compared: 0x445c30

    const char* enumName;       // 50
    BSFixedString abbreviation; // 58
    std::uint8_t unk60[0x50];   // 60
    std::int32_t unkB0;         // B0
    std::uint32_t unkB4;        // B4
    void* unkB8[10];            // B8
    Skill* skill;                    // 108
    std::uint32_t unk110;            // 110
    std::uint32_t unk114;            // 114
    BGSSkillPerkTreeNode* perkTree;  // 118
    std::uint32_t perkTreeWidth;     // 120
    std::uint32_t unk124;            // 124
};
static_assert(offsetof(ActorValueInfo, unkB0) == 0xB0, "ActorValueInfo::unkB0 offset");
static_assert(offsetof(ActorValueInfo, unkB8) == 0xB8, "ActorValueInfo::unkB8 offset");
static_assert(offsetof(ActorValueInfo, abbreviation) == 0x58, "abbreviation offset");
static_assert(offsetof(ActorValueInfo, skill) == 0x108, "skill offset");
static_assert(offsetof(ActorValueInfo, perkTree) == 0x118, "perk tree offset");
static_assert(sizeof(ActorValueInfo) == 0x128, "ActorValueInfo size");
