// Source exposure: mixed (pinned image listing; CrashLogger PDB names).
// SPDX-License-Identifier: CC0-1.0
// Code origin: original, from the pinned image listing; the class name from the CrashLogger PDB.
// GFxMovieRoot: CRASHLOGGER_PDB(59818@2026.10.24) STANDIN
// GFxMovieRootBase00, unk08: GUESS(low) STANDIN; a partial view, the base offsets and destructor slots are observed
// GFxStateBag: from GFxStateBag_d48ba0.h, labelled there
#pragma once

#include <cstdint>

#include "GFxStateBag_d48ba0.h"

// The primary base.
class GFxMovieRootBase00
{
public:
    virtual ~GFxMovieRootBase00();  // 00
    std::uint64_t unk08;  // 08
};
static_assert(sizeof(GFxMovieRootBase00) == 0x10, "GFxMovieRootBase00 size");

// The movie that characters belong to, with its states at offset 0x10; partial view.
class GFxMovieRoot : public GFxMovieRootBase00, public GFxStateBag
{
public:
    GFxMovieRoot();
    ~GFxMovieRoot() override;
};
