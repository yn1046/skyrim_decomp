// Source exposure: mixed (pinned image listing, CommonLibSSE-NG declarations, CrashLogger PDB names and shared headers with sibling credits).
// Code origin: reconstructed from the pinned listing with the common subrecords adapted from the units credited below.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Adapted bodies: Load follows the record loop and common subrecords in skyrim_shared/forms/BGSApparatus_25c640.cpp and skyrim_shared/forms/BGSFootstep_31c7c0.cpp (MIT).
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0x445d60 ActorValueInfo::Load
// kAVSK, kPNAM, kCNAM, kANAM, kICON, kFULL, kDESC, kOBND, kEDID, kVMAD, a_mod, node, nodes, chunkID, i, buffer, context, editorID, text, settings, id: GUESS(low)
// CI hash: 0x445d60 ?Load@ActorValueInfo@@UEAA_NPEAVTESFile@@@Z
#include "ActorValueInfo_445d60.h"

constexpr int kANAM = 0x4D414E41;
constexpr int kCNAM = 0x4D414E43;
constexpr int kPNAM = 0x4D414E50;
constexpr int kEDID = 0x44494445;
constexpr int kVMAD = 0x44414D56;
constexpr int kOBND = 0x444E424F;
constexpr int kAVSK = 0x4B535641;
constexpr int kICON = 0x4E4F4349;
constexpr int kFULL = 0x4C4C5546;
constexpr int kDESC = 0x43534544;

// Reads an actor value record and resolves the connections between skill nodes.
bool ActorValueInfo::Load(TESFile* a_mod)
{
    if (static_cast<std::uint8_t>(a_mod->GetFormType()) != 0x5F) {
        return false;
    }
    PrepareLoad(*a_mod);
    SetInitialized(false);
    BSScrapArray<BGSSkillPerkTreeNode*> nodes;
    for (int chunkID = a_mod->GetCurrentSubRecordType(); chunkID != 0; chunkID = a_mod->GetCurrentSubRecordType()) {
        switch (chunkID) {
        case kEDID: {
            AutoMemContext context(kFormTextContext);
            AutoScrapBuffer buffer(a_mod->GetChunkSize(), kScratchAlignment);
            char* editorID = static_cast<char*>(buffer.QPtr());
            a_mod->ReadData(editorID, kEditorIDReadLimit);
            SetFormEditorID(editorID);
            break;
        }
        case kOBND:
            LoadObjectBound(a_mod);
            break;
        case kVMAD:
            LoadScriptData(a_mod);
            break;
        case kFULL:
            TESFullName::LoadFullNameChunk(this, a_mod);
            break;
        case kDESC:
            TESDescription::LoadDescriptionChunk(this, a_mod);
            break;
        case kICON:
            TESTexture::ReadTextureData(this, a_mod);
            break;
        case kPNAM: {
            // NOTE: original assumes allocation succeeds. A failed append leaves the node unowned.
            auto* node = new BGSSkillPerkTreeNode(0, this);
            if (node->LoadNode(a_mod)) {
                nodes.Add(node);
            } else {
                delete node;
            }
            break;
        }
        case kCNAM: {
            std::uint32_t id;
            a_mod->ReadData(&id, sizeof(id));
            if (a_mod->IsBigEndian()) {
                ByteOrder::Swap(id);
            }
            unk124 = id;
            break;
        }
        case kANAM: {
            if (a_mod->GetChunkSize()) {
                // The record supplies the size of the stack buffer and the terminator.
                auto* text = static_cast<char*>(_alloca(a_mod->GetChunkSize()));
                a_mod->ReadChunk(text);
                abbreviation = text;
            } else {
                abbreviation = g_emptyText1b58020;
            }
            // NOTE: original falls through to the skill data check after setting the abbreviation.
        }
        case kAVSK:
            if (skill && a_mod->GetChunkSize()) {
                Skill settings{1.0f, 0.0f, 1.0f, 20.0f};
                a_mod->ReadData(&settings, sizeof(settings));
                if (a_mod->IsBigEndian()) {
                    SwapEndian(settings.useMult);
                    SwapEndian(settings.offsetMult);
                    SwapEndian(settings.improveMult);
                    SwapEndian(settings.improveOffset);
                }
                skill->useMult = settings.useMult;
                skill->offsetMult = settings.offsetMult;
                skill->improveMult = settings.improveMult;
                skill->improveOffset = settings.improveOffset;
            }
            break;
        }
        if (!a_mod->SeekNextSubrecord()) {
            break;
        }
    }
    if (nodes.size()) {
        perkTree = nodes[0];
    }
    for (std::uint32_t i = 0; i < nodes.size(); ++i) {
        nodes[i]->Function645710(&nodes);
    }
    return true;
}
