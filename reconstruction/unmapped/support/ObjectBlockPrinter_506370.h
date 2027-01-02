// Source exposure: mixed (community headers; merged units; the pinned image listing).
// Code origin: adapted from the merged units unmapped/support/FreeFunction_fc9ec0.h and unmapped/support/Obj509820.cpp, checked against the pinned image; the walk is the template of unmapped/support/FreeFunction_4294b0.h.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// BSsprintf: GUESS(low); the name of the merged bsmain/INISettingCollection_fd0c20.h
// ObjectBlockDatabase, ObjectBlockTable, ObjectBlockHandle, ObjectBlockPrinter, GetModel, ModelReport, Print, g_unnamedModel, g_modelLineFormat: GUESS(low)
// Data, Instance, Tombstone, Push, stream, text, threshold, report, model, holders, name: GUESS(low)
// a_buffer, a_size, a_format, a_queues, a_entry, a_queue, a_block, a_handle, a_node, a_which, queue: GUESS(low)
// Obj509820, Queue509820, Node509820, Push, a_node, a_which, queue: from the merged Obj509820.h and Obj509820.cpp, labelled there
#pragma once

#include <cstddef>
#include <cstdint>

#include "../../skyrim_shared/world/BGSDistantObjectBlock_505690.h"
#include "FreeFunction_4294b0.h"
#include "Global31eeb80.h"
#include "Obj509820.h"

// Writes formatted text into a buffer.
// noexcept: the caller's handle and model are live at the call, the later call to AdvanceChars needs its entry in the
// exception table, and the callee only formats with the C runtime, which cannot throw
int BSsprintf(char* a_buffer, std::size_t a_size, const char* a_format, ...) noexcept;  // callee at 0x118990

// Appends a_node to the queue that the low bit of a_which picks, under the spin lock of that queue.
// noinline: own body at 0x509820, compared by the merged unit unmapped/support/Obj509820.cpp; the image calls it out of line
__declspec(noinline) inline void Obj509820::Push(Queue509820* a_queues, Node509820* a_node, std::uint32_t a_which)
{
    Queue509820* const queue = &a_queues[a_which & 1];
    if (!a_node) {
        return;
    }
    // the lock guards the tail; let other threads run while one of them holds it
    while (_InterlockedCompareExchange(&queue->lock, 1, 0) != 0) {
        ::Sleep(0);
    }
    _mm_mfence();  // queue accesses stay inside the lock
    *queue->tail = a_node;
    queue->tail = &a_node->next;
    queue->lock = 0;
    _mm_mfence();  // other threads see the release
}

// Marks a slot of the table whose entry was removed.
extern std::uint32_t g_tombstone20b3328;

// What the walk needs to know about the database of distant object blocks.
struct ObjectBlockDatabase
{
    using Data = BGSDistantObjectBlock*;

    // The database itself.
    static void* Instance() { return Global31eeb80::unk; }
    // What a slot holds after its entry was removed.
    static void* Tombstone() { return &g_tombstone20b3328; }
    // Appends an entry to the release queue that a_queue picks.
    static void Push(void* a_queues, void* a_entry, std::uint32_t a_queue)
    {
        Obj509820::Push(static_cast<Queue509820*>(a_queues), static_cast<Node509820*>(a_entry), a_queue);
    }
    // Shares the model of a block with the caller, who gets a reference of his own.
    static NiPointer<DistantObjectNode> GetModel(const Data& a_block) { return a_block->rootNode; }
};

// The table of the loaded distant object blocks.
using ObjectBlockTable = EntryTable4294b0<ObjectBlockDatabase>;
// Keeps the entry of a block in memory as long as it lives.
using ObjectBlockHandle = EntryHandle4294b0<ObjectBlockDatabase>;

// The text for a model without a name, and the format of a line; takes a count, a name and a scale.
extern const char g_unnamedModel[];     // rva: 0x18e1780
extern const char g_modelLineFormat[];  // rva: 0x18e1790

// Where the lines about models are written, and how many holders a model must exceed to get one.
// The merged FreeFunction_fc9ec0.h has it as ModelListfc9ec0, but its smart pointer clashes with the one the blocks use.
struct ModelReport
{
    // Writes a line with holder count, name and scale of the block's model if it has more holders than the threshold.
    void Print(const ObjectBlockHandle& a_handle)
    {
        const NiPointer<DistantObjectNode> model = ObjectBlockDatabase::GetModel(a_handle.entry->data);
        const std::uint32_t                holders = model->_refCount;  // includes the reference that model takes here
        if (holders > threshold) {
            const char* const name = model->name;
            BSsprintf(text, sizeof(text), g_modelLineFormat, holders, name ? name : g_unnamedModel, model->scale);
            if (stream) {
                stream->AdvanceChars(text);  // writes the characters of the line to the stream
            }
        }
    }

    NiBinaryStream* stream;       // 000
    char            text[0x184];  // 008, room for one line
    std::uint32_t   threshold;    // 18C
};
static_assert(offsetof(ModelReport, threshold) == 0x18C, "ModelReport::threshold offset");

// The visitor of the walk: reports the model of every block it is shown.
struct ObjectBlockPrinter
{
    // Hands the entry to the report.
    void operator()(const ObjectBlockHandle& a_handle) const { report->Print(a_handle); }

    ModelReport* report;  // 00
};

// Shows every loaded or failed block to the printer; ForEach comes from the included FreeFunction_4294b0.h.
extern template void ObjectBlockTable::ForEach<ObjectBlockPrinter>(ObjectBlockPrinter&);  // compared: 0x506370
