// Source exposure: mixed (the Fallout 4 sibling decompilation; community headers; merged units; the pinned image listing).
// Code origin: adapted from momusdigital/f4_decomp@ac7151ed (CC0-1.0), checked against the pinned image.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140140000_9_f4_mbstarray.cpp:11
// Adapted bodies: TESActorBaseData::LoadGame, SetAllocSize, BGSLoadFormBuffer::GetChanged
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0x1ddaf0 TESActorBaseData::LoadGame
// compared: 0x1ddaf0
#include "TESActorBaseData_1ddaf0.h"

// Reads an actor's base data and its list of factions from a save.
void TESActorBaseData::LoadGame(BGSLoadFormBuffer* a_buf)
{
    const AutoMemContext context(kFormContext);

    if (a_buf->GetChanged(kBaseDataBit)) {
        const bool wasFemale = IsFemale();
        a_buf->LoadDataEndian(&actorData, sizeof(actorData), kSingleBytes);

        // A sex that differs in the save flips the recorded sex change of this actor; the sex itself stays as it was.
        if (IsFemale() != wasFemale) {
            TESForm* const form = dynamic_cast<TESForm*>(this);
            if (form) {
                // A first change of sex is recorded; a change back to the original sex takes the record away.
                if (!gBGSSaveLoadGame->GetChange(form, kGenderChange)) {
                    Function1dd990(kGenderChange);
                } else {
                    Function1dd9c0(kGenderChange);
                }
            }
        }
        if (wasFemale) {
            actorData.actorBaseFlags |= ACTOR_BASE_DATA::kFemale;
        } else {
            actorData.actorBaseFlags &= ~ACTOR_BASE_DATA::kFemale;
        }
    }

    if (a_buf->GetChanged(kFactionsBit)) {
        const std::uint32_t count = a_buf->LoadVariableSizedValue();
        factions.Clear();
        SetAllocSize(factions, count);
        for (std::uint32_t i = 0; i < count; ++i) {
            FACTION_RANK factionRank = { nullptr, 0 };
            std::uint32_t formID = 0;
            a_buf->LoadFormID(formID);
            factionRank.faction = dynamic_cast<TESFaction*>(TESForm::LookupFormById(formID));
            a_buf->LoadDataEndian(&factionRank.rank, sizeof(factionRank.rank), kSingleBytes);
            factions.Add(factionRank);
        }

        // The loop above also adds entries whose faction no longer exists; drop them now that the whole list is read.
        // Every removal moves the end, so the loop asks for it again at each step.
        for (FactionArray::Iterator it = factions.Begin(); factions.End() != it;) {
            if (!(*it).faction) {
                it = factions.Remove(it);
            } else {
                ++it;
            }
        }
    }
}
