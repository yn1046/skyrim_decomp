// Source exposure: mixed (community headers; the public Fallout 4 sibling through the included shared header; the pinned image listing).
// Code origin: written from the pinned image listing; the read through the thread-safe handle follows TESFile::ReadFormHeader of TESFile.cpp.
// SPDX-License-Identifier: CC0-1.0
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0x1cf2e0 TESFile::ReadChunkHeader
// Adapted bodies: TESFile::ReadChunkHeader, the read step from skyrim_shared/forms/TESFile.cpp (TESFile::ReadFormHeader, CC0-1.0); TESFile::IsCompressed, from there too
#include "TESFile_1cf2e0.h"

#include <cstring>

namespace {
    const std::uint32_t kCompressedFlag  = 0x00040000;
    const std::uint32_t kChunkHeaderSize = sizeof(ChunkHeader1ce180);
}

// Whether the data of the current record is stored compressed; that of the file header record never is.
inline bool TESFile::IsCompressed() const
{
    return currentform.form != g_tes4RecordType && (currentform.flags & kCompressedFlag) != 0;
}

// Reads the type and the size of the next chunk; without one, both are cleared.
bool TESFile::ReadChunkHeader()
{
    ChunkHeader1ce180 header;
    std::uint32_t     count = 0;
    if (IsCompressed()) {
        const std::uint32_t offset = formoffset;
        if (!decompressedFormBuffer) {
            Function1cee60();
        }
        if (decompressedFormBuffer && offset < decompressedFormBufferSize) {
            const ChunkHeader1ce180* stored = reinterpret_cast<const ChunkHeader1ce180*>(decompressedFormBuffer + offset);
            header.type = stored->type;
            header.size = stored->size;
            count       = kChunkHeaderSize;
        }
    } else if (g_threadSafeFiles && unk029) {
        void* handle = unk018;
        if (handle) {
            if (unk024 < unk020) {
                count = (unk024 + kChunkHeaderSize > unk020) ? unk020 - unk024 : kChunkHeaderSize;
                // NOTE: original gives the size of the copy also as the room for it, so the check of memcpy_s never fails
                memcpy_s(&header, count, static_cast<char*>(handle) + unk024, count);
                unk024 += count;
            }
        }
    } else if (file) {
        count = file->Read(&header, kChunkHeaderSize);
    }
    if (count != kChunkHeaderSize) {
        currentchunkID  = 0;
        actualChunkSize = 0;
        return false;
    }
    if (bigEndian) {
        ByteOrder::Swap(header.type);
        ByteOrder::Swap(header.size);
    }
    actualChunkSize = header.size;
    currentchunkID  = header.type;
    // a chunk of this type only holds the size of the one after it
    if (currentchunkID == TESFile_1ce180::kLongChunkType) {
        std::uint32_t size = 0;
        ReadData(&size, sizeof(size));
        if (bigEndian) {
            ByteOrder::Swap(size);
        }
        SeekNextSubrecord();
        actualChunkSize = size;
    }
    return true;
}
