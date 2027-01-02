// Source exposure: mixed (the pinned image listing; community headers, CrashLogger PDB names and names of the 2013 linker map through the included headers).
// Code origin: original reconstruction from the pinned image listing; names as labelled below
// SPDX-License-Identifier: CC0-1.0
// BGSTerrainManager, worldSpace, BGSTerrainNode, manager, TESWorldSpace: CRASHLOGGER_PDB(59818@2026.10.24); partial views
// TESForm, GetFormEditorID: from declarations/TESForm.h; BSResource, Entry, EntryDBBase, Acquire, ErrorCode, Traits50db50: from bssystem/EntryDBBase_20bd20.h; labelled there
// Handle50d940, Object50d940, Function50d940: from FreeFunction_50d940.h; Function51cb50: from FreeFunction_51cb50.h; labelled there
// Function50aab0, TreeFileID, TreeRequestArgs, TreeTable, TreeDatabase, Request, RequestByName, FindAndRequest, node, level, table: GUESS(low)
// g_subsystemC31f4e38: GUESS(low); the name of the merged skyrim_shared/world/BGSTerrainManager_5169f0.h
// g_onPending2079500: GUESS(low); the name of the merged bssystem/IEntryDB_ecdbc0.h
// a_path, a_name, a_entry, a_result, a_args, a_priority, a_trees, a_node, a_level, a_x, a_y: GUESS(low)
#pragma once

#include <cstddef>
#include <cstdint>

#include "../../../../reconstruction/bssystem/EntryDBBase_20bd20.h"
#include "../../../../reconstruction/declarations/TESForm.h"
#include "../../../../reconstruction/unmapped/support/FreeFunction_50d940.h"
#include "../../../../reconstruction/unmapped/support/FreeFunction_51cb50.h"

class TESWorldSpace : public TESForm
{
};

class BGSTerrainManager
{
public:
    std::uint64_t  unk00;       // 00
    TESWorldSpace* worldSpace;  // 08
};

// One square of the distant landscape.
struct BGSTerrainNode
{
    BGSTerrainManager* manager;  // 00
};

// The name of a tree file, made from its path.
struct TreeFileID : public BSResource::ID
{
    explicit TreeFileID(const char* a_path);  // callee at 0xed3e80
};

// What the load of a tree file needs besides the file.
struct TreeRequestArgs
{
    BGSTerrainNode* node;   // 00
    std::uint32_t   level;  // 08
};
static_assert(sizeof(TreeRequestArgs) == 0x10, "TreeRequestArgs size");

extern void (*g_onPending2079500)();  // data at 0x2079500

// The entries of the tree files.
struct TreeTable : public BSResource::EntryDBBase<Traits50db50>
{
    BSResource::ErrorCode Request(const char* a_path, BSResource::Entry<Traits50db50>* a_entry, Handle50d940& a_result, std::uint32_t a_priority, const TreeRequestArgs& a_args);  // callee at 0x50fc30

    // Requests the file of a path; a hook runs while the file is still being loaded.
    BSResource::ErrorCode FindAndRequest(const char* a_path, Handle50d940& a_result, std::uint32_t a_priority, const TreeRequestArgs& a_args)
    {
        return RequestByName(TreeFileID(a_path), a_path, a_result, a_priority, a_args);
    }

    BSResource::ErrorCode RequestByName(const BSResource::ID& a_name, const char* a_path, Handle50d940& a_result, std::uint32_t a_priority, const TreeRequestArgs& a_args)
    {
        BSResource::ErrorCode            result = BSResource::ErrorCode::kNotExist;
        BSResource::Entry<Traits50db50>* entry = nullptr;
        if (Acquire(a_name, entry, false)) {
            result = Request(a_path, entry, a_result, a_priority, a_args);
            if (result == BSResource::ErrorCode::kBusy) {
                g_onPending2079500();
            }
        }
        return result;
    }
};

// The database of the distant trees.
struct TreeDatabase
{
    std::uint8_t unk00[0xD0];  // 00
    TreeTable    table;        // D0
};
static_assert(offsetof(TreeDatabase, table) == 0xD0, "TreeDatabase::table offset");

extern TreeDatabase* g_subsystemC31f4e38;  // data at 0x31f4e38

BSResource::ErrorCode Function50aab0(Handle50d940& a_trees, BGSTerrainNode* a_node, std::uint32_t a_level, std::int16_t a_x, std::int16_t a_y);  // compared: 0x50aab0
