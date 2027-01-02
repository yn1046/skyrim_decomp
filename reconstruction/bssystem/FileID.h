// Source exposure: mixed (the Fallout 4 sibling decompilation; merged units; the pinned image listing).
// Code origin: moved here from the merged skyrim_shared/audio/BGSStandardSoundDef_32c330.h; the constructor is declared from the sibling and the pinned image.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_1404c0000_2_f2.cpp:36 (fileID), :41 (setFileID)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140f80000_f_o2.cpp:730 (declares the constructor)
// Adapted bodies: FileID::fileID and FileID::setFileID, both from momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_1404c0000_2_f2.cpp
// BSResource: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// FileID: EXE_RTTI; the key of the resource directories in the type descriptors that bssystem/EntryDB_246130.h names
// FileID::FileID, fileID, setFileID, uiFile, uiExt: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0)
// a_file, a_ext, a_id: GUESS(low)
#pragma once

#include <cstdint>

namespace BSResource
{
    // The name of a file without its folder, as two hashes.
    struct FileID
    {
        // The name of no file yet: the hashes are filled in later.
        FileID() = default;
        // Names a file by the hashes of its name and its extension.
        FileID(std::uint32_t a_file, std::uint32_t a_ext);  // callee at 0xed3d40

        // The name and extension hashes as one number.
        std::uint64_t fileID() const { return uiFile | (static_cast<std::uint64_t>(uiExt) << 32); }

        // Takes both hashes from one number.
        void setFileID(std::uint64_t a_id)
        {
            uiFile = static_cast<std::uint32_t>(a_id);
            uiExt = static_cast<std::uint32_t>(a_id >> 32);
        }

        std::uint32_t uiFile;  // 00
        std::uint32_t uiExt;   // 04
    };
    static_assert(sizeof(FileID) == 0x8, "FileID size");
}
