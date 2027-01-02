// Source exposure: mixed (the pinned image listing; the sources of the included header: community declarations, CrashLogger PDB names, run-time type information, sibling sources).
// Code origin: original reconstruction from the pinned image listing
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// InventoryChanges, InventoryEntryData, ExtraDataList, TESObjectREFR, Function23c830: from skyrim_shared/inventory/InventoryEntryData_229a20.h, labelled there; the function has no better name in any source
// BSSimpleList: from leaves/SimpleListDeletingDtor.h, labelled there
// kLeveledInventory: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); TESObjectREFR::ChangeFlags there
#pragma once

#include "skyrim_shared/inventory/InventoryEntryData_229a20.h"

// The change flag of a reference whose items from levelled lists changed.
constexpr std::uint32_t kLeveledInventory = 1 << 27;
