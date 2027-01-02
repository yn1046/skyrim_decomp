// Source exposure: mixed (the pinned image listing; CrashLogger PDB names).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// Recipe: reconstruction/recipes/o2-os.json
// 0x15a77bc __scrt_is_nonwritable_in_current_image
// CI hash: 0x15a77bc __scrt_is_nonwritable_in_current_image
// Adapted bodies: none
#include "FreeFunction_15a77bc.h"

namespace
{
    // Checks that the image header carries valid DOS, NT, and PE64 signatures.
    inline bool IsValidImageHeader(const PeDosHeader* a_dosHeader)
    {
        if (a_dosHeader->magic != kDosMagic) {
            return false;
        }

        const auto* const ntHeaders = reinterpret_cast<const PeNtHeaders*>(
            reinterpret_cast<const std::uint8_t*>(a_dosHeader) + a_dosHeader->peHeaderOffset);
        if (ntHeaders->signature != kNtSignature) {
            return false;
        }

        return ntHeaders->optionalHeader.magic == kPe64Magic;
    }

    // Finds the section header whose virtual range contains the given RVA.
    inline const PeSectionHeader* FindSectionForRva(
        const PeDosHeader* a_dosHeader,
        std::uintptr_t a_rva)
    {
        const auto* const base = reinterpret_cast<const std::uint8_t*>(a_dosHeader);
        const auto* const ntHeaders = reinterpret_cast<const PeNtHeaders*>(
            base + a_dosHeader->peHeaderOffset);

        const auto* const firstSection = reinterpret_cast<const PeSectionHeader*>(
            reinterpret_cast<const std::uint8_t*>(&ntHeaders->optionalHeader) +
            ntHeaders->fileHeader.optionalHeaderSize);
        const PeSectionHeader* const endSection =
            firstSection + ntHeaders->fileHeader.numberOfSections;

        for (const PeSectionHeader* section = firstSection; section != endSection; ++section) {
            if (a_rva >= section->virtualAddress &&
                a_rva < section->virtualAddress + section->virtualSize) {
                return section;
            }
        }
        return nullptr;
    }
}

// Returns whether a_target lies in a non-writable section of the current executable image.
extern "C" bool __cdecl __scrt_is_nonwritable_in_current_image(const void* a_target)
{
    __try {
        if (!IsValidImageHeader(&g_currentImageHeader)) {
            return false;
        }

        const std::uintptr_t rva =
            reinterpret_cast<std::uintptr_t>(a_target) -
            reinterpret_cast<std::uintptr_t>(&g_currentImageHeader);
        const PeSectionHeader* const section = FindSectionForRva(&g_currentImageHeader, rva);
        if (!section) {
            return false;
        }

        if ((section->characteristics & kSectionWritableMask) != 0) {
            return false;
        }

        return true;
    } __except (_exception_code() == kExceptionAccessViolation ? kExceptionExecuteHandler : kExceptionContinueSearch) {
        return false;
    }
}
