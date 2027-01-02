// Source exposure: mixed (merged units; community headers; names of the Fallout 4 sibling decompilation through the included headers; the pinned image listing).
// Code origin: the walk is the merged template of unmapped/support/FreeFunction_4294b0.h with another database and printer; checked against the pinned image.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Adapted bodies: WriteModelLine and DistantTerrainModelPrinter::operator(), from ModelPrinterfc9ec0::operator() (unmapped/support/FreeFunction_fc9ec0.h)
// WriteModelLine, DistantTerrainDatabase, DistantTerrainModelPrinter, ModelReport, Data, Instance, Tombstone, Push, stream, text, threshold, report: GUESS(low)
// g_unnamedModelText, g_modelLineFormat, a_queues, a_entry, a_queue, a_report, a_chunk, a_handle, model, holders, name: GUESS(low)
// ModelReport is ModelListfc9ec0 of the merged FreeFunction_fc9ec0.h, whose scene classes cannot stand beside those of BGSTerrainManager_9976d0.h
#pragma once

#include <cstddef>
#include <cstdint>

#include "skyrim_shared/world/BGSQueuedTerrainDowngrade_51c340.h"
#include "skyrim_shared/world/BGSTerrainManager_511680.h"
#include "skyrim_shared/world/BGSTerrainManager_9976d0.h"
#include "skyrim_shared/world/BGSTerrainUtils_51cd40.h"
#include "unmapped/support/FreeFunction_4294b0.h"

// What the walk over the table needs to know about the database of distant terrain chunks.
struct DistantTerrainDatabase
{
    using Data = BGSTerrainChunk*;

    // The database itself.
    static void* Instance() { return TerrainChunkDB511680::GetSingleton(); }
    // The mark of a slot whose entry was removed.
    static void* Tombstone() { return &g_removedEntry20b3360; }
    // Appends an entry that nobody holds any more to the release queue that a_queue picks.
    static void Push(void* a_queues, void* a_entry, std::uint32_t a_queue)
    {
        static_cast<QueuedTaskQueue51c340*>(a_queues)->Function514ca0(static_cast<QueuedTaskEntry51c340*>(a_entry), a_queue);
    }
};

// Where the lines about models go, and how many holders a model must exceed to get one.
struct ModelReport
{
    NiBinaryStream* stream;       // 000
    char            text[0x184];  // 008
    std::uint32_t   threshold;    // 18C
};
static_assert(offsetof(ModelReport, threshold) == 0x18C, "ModelReport::threshold offset");

// The text for a model without a name, and the format of a line; takes a count, a name and a scale.
extern const char g_unnamedModelText[];  // data at 0x18e1780
extern const char g_modelLineFormat[];   // data at 0x18e1790

// Writes a line with the holder count, name and scale of a chunk's model if the model has more holders than the threshold.
// The model is the scene node of the chunk, which must be there; the count includes the reference this function takes.
inline void WriteModelLine(ModelReport* a_report, const DistantTerrainDatabase::Data& a_chunk)
{
    const NiPointer<NiAVObject> model = a_chunk->unk18;      // the scene node
    const std::uint32_t         holders = model->_refCount;  // includes the reference that model takes here
    if (holders > a_report->threshold) {
        const char* const name = model->name.value;
        BSsprintf(a_report->text, sizeof(a_report->text), g_modelLineFormat, holders, name ? name : g_unnamedModelText, model->local.scale);
        if (a_report->stream) {
            a_report->stream->AdvanceChars(a_report->text);  // writes the line to the stream
        }
    }
}

// Writes the line for the model of each terrain chunk that the walk shows it.
struct DistantTerrainModelPrinter
{
    // Passes the chunk of the held entry on.
    void operator()(const EntryHandle4294b0<DistantTerrainDatabase>& a_handle) const { WriteModelLine(report, a_handle.entry->data); }

    ModelReport* report;  // 00
};
