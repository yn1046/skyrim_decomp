// Source exposure: mixed (the Fallout 4 sibling decompilation; pinned image listing; CommonLibSSE-NG declarations; CrashLogger PDB names; project units named below; the included headers bscore/BSReadWriteLock.h and bscore/BSTArray_ce0a20.h).
// Code origin: original reconstruction from the pinned image listing; the inline GetOwner and GetEncounterZone helpers follow the merged TESObjectCELL unit's bodies of those functions (TESObjectCELL.cpp in this folder).
// Adapted bodies: TESActorBaseData::Function1dd990 from skyrim_shared/forms/TESActorBaseData_1dd990.cpp and TESActorBaseData::Function1dd9c0 from skyrim_shared/forms/TESActorBaseData_1dd9c0.cpp (this project); none known from outside the project.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// TESObjectCELL, TESFullName, TESWorldSpace, BGSEncounterZone, ExtraDataList, LOADED_CELL_DATA, TESNPC, TESActorBase, TESActorBaseData, TESBoundObject, TESFaction, PlayerCharacter: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// TESObjectREFR, TESObjectREFR::GetBaseObject, TESObjectCELL::cellFlags, TESObjectCELL::extraList, TESObjectCELL::worldSpace, TESObjectCELL::loadedData, TESObjectCELL::GetOwner: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// BaseExtraList, BaseExtraList::data, BaseExtraList::presence, PresenceBitfield, ExtraDataList::_extraData, ExtraDataList::_lock, BSExtraData: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// FACTION_RANK, faction, rank, ACTOR_BASE_DATA, actorBaseFlags, magickaOffset, staminaOffset, level, calcLevelMin, calcLevelMax, speedMult, baseDisposition, templateUseFlags, healthOffset, bleedoutOverride, TESActorBaseData::actorData, deathItem, voiceType, baseTemplateForm, templateForms, factions, TESLevItem, BGSVoiceType: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// TESWorldSpace::encounterZone, LOADED_CELL_DATA::encounterZone, kIsInteriorCell, faction: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// ExtraDataList::GetRank, ExtraDataList::GetOwner, ExtraDataList::GetEncounterZone, BGSRelationship, BGSRelationship::GetRelationshipFavorPointsValue: CRASHLOGGER_PDB(59818@2026.10.24)
// TESObjectCELL::GetEncounterZone: COMMUNITY(meh321/AddressLibraryDatabase@0379cb6, permission)
// BGSEncounterZone::zoneOwner, gDefaultEncounterZone, TESActorBaseData::Function1dd650, PlayerCharacter::Function75b060, g_player3230778: GUESS(low); the names merged units already use
// TESObjectCELL::IsOwnerOrInOwningFaction, TESObjectREFR::baseObject, kPlayerBaseID, kNoRank, npc, owner, inRank, zone, isPlayer: GUESS(low)
// TESBoundObject::unk20, TESObjectCELL::unk30, TESObjectCELL::unk42, TESObjectCELL::unk68, TESWorldSpace::unk000, LOADED_CELL_DATA::unk000, BGSEncounterZone::unk28, TESObjectREFR::unk00: GUESS(low)
// TESActorBaseData::LoadGame: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0)
// ACTOR_BASE_DATA::Flag, kFemale, TESActorBaseData::IsFemale: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// Function1dd990, Function1dd9c0, a_changeFlags: as in the merged units of these functions
// a_buf: GUESS(low)
// TESForm: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); this class and the types declared with it are labelled in the included skyrim_shared/forms/TESForm.h
// BaseFormComponent: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); through skyrim_shared/forms/BaseFormComponent.h
// TESForm::formID, TESForm::formType, FormType::NPC, FormType::Faction: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); through skyrim_shared/forms/TESForm.h
#pragma once

#include <cstddef>
#include <cstdint>

#include "../../bscore/BSReadWriteLock.h"
#include "../../bscore/BSTArray_ce0a20.h"
#include "../forms/TESForm.h"

static_assert(0x20 == sizeof(TESForm), "the form base takes 0x20 bytes");

class TESFullName : public BaseFormComponent
{
public:
    const char* fullName;
};

class TESFaction : public TESForm
{
};

class TESBoundObject : public TESForm
{
public:
    std::uint8_t unk20[0x10];
};
static_assert(0x30 == sizeof(TESBoundObject), "the bound object base takes 0x30 bytes");

class BGSVoiceType;
class TESLevItem;

struct FACTION_RANK
{
    TESFaction* faction;  // 00
    std::int8_t rank;     // 08
};
static_assert(sizeof(FACTION_RANK) == 0x10, "FACTION_RANK size");

// The numbers and flags of an actor's base data.
struct ACTOR_BASE_DATA
{
    enum Flag : std::uint32_t
    {
        kFemale = 1 << 0,
    };

    std::uint32_t actorBaseFlags;    // 00
    std::int16_t  magickaOffset;     // 04
    std::int16_t  staminaOffset;     // 06
    std::uint16_t level;             // 08
    std::uint16_t calcLevelMin;      // 0A
    std::uint16_t calcLevelMax;      // 0C
    std::uint16_t speedMult;         // 0E
    std::uint16_t baseDisposition;   // 10
    std::uint16_t templateUseFlags;  // 12
    std::int16_t  healthOffset;      // 14
    std::int16_t  bleedoutOverride;  // 16
};
static_assert(sizeof(ACTOR_BASE_DATA) == 0x18, "ACTOR_BASE_DATA size");

// The part of an actor's base form that holds its numbers, its voice and its factions.
class TESActorBaseData : public BaseFormComponent
{
public:
    void LoadGame(BGSLoadFormBuffer* a_buf);  // compared: 0x1ddaf0

    // Add and remove change flags of the actor base that this data is part of.
    void Function1dd990(std::uint32_t a_changeFlags);
    void Function1dd9c0(std::uint32_t a_changeFlags);

    // True for a female actor base.
    bool IsFemale() const { return (actorData.actorBaseFlags & ACTOR_BASE_DATA::kFemale) != 0; }
    // The actor's rank in the faction, or a negative value when it is not a member.
    std::int8_t Function1dd650(const TESFaction* faction, bool isPlayer) const;

    // 08
    ACTOR_BASE_DATA actorData;
    // 20
    TESLevItem* deathItem;
    // 28
    BGSVoiceType* voiceType;
    // 30
    TESForm* baseTemplateForm;
    // 38
    TESForm** templateForms;
    // 40
    BSTArray<FACTION_RANK, BSTArrayHeapAllocator> factions;
};
static_assert(sizeof(TESActorBaseData) == 0x58, "TESActorBaseData size");

// The base form of an actor. Partial view: the bases after the actor base data are left out.
class TESActorBase : public TESBoundObject, public TESActorBaseData
{
};

// Records changes on the actor base, so that the next save holds them.
// The body, its test included, is the one of the merged function 0x1dd990 (skyrim_shared/forms/TESActorBaseData_1dd990.cpp), which is expanded here.
inline void TESActorBaseData::Function1dd990(std::uint32_t a_changeFlags)
{
    TESActorBase* const owner = static_cast<TESActorBase*>(this);
    if (owner) {
        owner->AddChange(a_changeFlags);
    }
}

// Takes recorded changes of the actor base back.
// The body, its test included, is the one of the merged function 0x1dd9c0 (skyrim_shared/forms/TESActorBaseData_1dd9c0.cpp), which is expanded here.
inline void TESActorBaseData::Function1dd9c0(std::uint32_t a_changeFlags)
{
    TESActorBase* const owner = static_cast<TESActorBase*>(this);
    if (owner) {
        owner->RemoveChange(a_changeFlags);
    }
}

class TESNPC : public TESActorBase
{
};

class TESObjectREFR
{
public:
    // The base object the reference places.
    TESBoundObject* GetBaseObject();

    std::uint8_t unk00[0x40];
    // 40
    TESForm* baseObject;
};

class PlayerCharacter : public TESObjectREFR
{
public:
    // A positive value when the player has standing with the faction.
    std::int32_t Function75b060(TESFaction* faction);
};

extern PlayerCharacter* g_player3230778;

class BGSRelationship
{
public:
    static std::int32_t GetRelationshipFavorPointsValue(TESForm* npc, TESForm* other);
};

class BGSEncounterZone : public TESForm
{
public:
    // 20
    TESForm* zoneOwner;
    std::uint8_t unk28[0x8];
};

extern BGSEncounterZone* gDefaultEncounterZone;

struct BSExtraData;

// The pieces of extra data and which kinds there are.
class BaseExtraList
{
public:
    struct PresenceBitfield;

    virtual ~BaseExtraList();  // 00

    BSExtraData*      data;      // 08
    PresenceBitfield* presence;  // 10
};
static_assert(sizeof(BaseExtraList) == 0x18, "BaseExtraList size");

class ExtraDataList
{
public:
    std::int32_t GetRank();
    TESForm* GetOwner();
    BGSEncounterZone* GetEncounterZone();

    // 00
    BaseExtraList _extraData;
    // 18
    mutable BSReadWriteLock _lock;
};
static_assert(0x20 == sizeof(ExtraDataList), "ExtraDataList size");

class TESWorldSpace
{
public:
    std::uint8_t unk000[0x220];
    // 220
    BGSEncounterZone* encounterZone;
};

struct LOADED_CELL_DATA
{
    std::uint8_t unk000[0x160];
    // 160
    BGSEncounterZone* encounterZone;
};

class TESObjectCELL : public TESForm, public TESFullName
{
public:
    enum : std::uint16_t
    {
        kIsInteriorCell = 1 << 0
    };

    enum : std::int32_t
    {
        kNoRank = -1
    };

    enum : std::uint32_t
    {
        kPlayerBaseID = 7
    };

    bool IsOwnerOrInOwningFaction(TESNPC* npc);

    BGSEncounterZone* GetEncounterZone()
    {
        if (loadedData) {
            return loadedData->encounterZone;
        }
        BGSEncounterZone* zone = extraList.GetEncounterZone();
        if (!zone && !(cellFlags & kIsInteriorCell) && worldSpace) {
            zone = worldSpace->encounterZone;
        }
        return zone;
    }

    TESForm* GetOwner()
    {
        TESForm* owner = extraList.GetOwner();
        if (!owner) {
            BGSEncounterZone* zone = GetEncounterZone();
            if (zone && zone != gDefaultEncounterZone) {
                owner = zone->zoneOwner;
            }
        }
        return owner;
    }

    // 30
    std::uint8_t unk30[0x10];
    // 40
    std::uint16_t cellFlags;
    // 42
    std::uint8_t unk42[0x6];
    // 48
    ExtraDataList extraList;
    // 68
    std::uint8_t unk68[0xC0];
    // 128
    TESWorldSpace* worldSpace;
    // 130
    LOADED_CELL_DATA* loadedData;
};
static_assert(offsetof(TESObjectCELL, extraList) == 0x48, "the extra data sits at 0x48");
static_assert(offsetof(TESObjectCELL, worldSpace) == 0x128, "the world space sits at 0x128");
static_assert(offsetof(TESObjectCELL, loadedData) == 0x130, "the loaded data sits at 0x130");
