// Source exposure: mixed (the pinned image listing; CrashLogger PDB names).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// __scrt_is_nonwritable_in_current_image: CRASHLOGGER_PDB(59818@2026.10.24)
// _exception_code: GUESS(high); the compiler's name for GetExceptionCode
// PeDosHeader, PeFileHeader, PeOptionalHeader, PeNtHeaders, PeSectionHeader, magic, reserved02, peHeaderOffset, machine, numberOfSections, timeDateStamp, symbolTablePointer, numberOfSymbols, optionalHeaderSize, characteristics, signature, fileHeader, optionalHeader, name, virtualSize, virtualAddress, rawDataSize, rawDataPointer, relocationsPointer, lineNumbersPointer, relocationCount, lineNumberCount: GUESS(low) STANDIN; partial views of the PE image headers
// g_currentImageHeader, kDosMagic, kNtSignature, kPe64Magic, kSectionWritableMask, kExceptionAccessViolation, kExceptionContinueSearch, kExceptionExecuteHandler, a_target: GUESS(low)
#pragma once

#include <cstddef>
#include <cstdint>

struct PeDosHeader
{
    std::uint16_t magic;
    std::uint8_t reserved02[0x3A];
    std::int32_t peHeaderOffset;
};

struct PeFileHeader
{
    std::uint16_t machine;
    std::uint16_t numberOfSections;
    std::uint32_t timeDateStamp;
    std::uint32_t symbolTablePointer;
    std::uint32_t numberOfSymbols;
    std::uint16_t optionalHeaderSize;
    std::uint16_t characteristics;
};

struct PeOptionalHeader
{
    std::uint16_t magic;
};

struct PeNtHeaders
{
    std::uint32_t signature;
    PeFileHeader fileHeader;
    PeOptionalHeader optionalHeader;
};

struct PeSectionHeader
{
    std::uint8_t name[8];
    std::uint32_t virtualSize;
    std::uint32_t virtualAddress;
    std::uint32_t rawDataSize;
    std::uint32_t rawDataPointer;
    std::uint32_t relocationsPointer;
    std::uint32_t lineNumbersPointer;
    std::uint16_t relocationCount;
    std::uint16_t lineNumberCount;
    std::uint32_t characteristics;
};

static_assert(offsetof(PeDosHeader, peHeaderOffset) == 0x3C, "DOS header offset");
static_assert(offsetof(PeNtHeaders, optionalHeader) == 0x18, "optional header offset");
static_assert(sizeof(PeSectionHeader) == 0x28, "section header size");

constexpr std::uint16_t kDosMagic = 0x5A4D;
constexpr std::uint32_t kNtSignature = 0x4550;
constexpr std::uint16_t kPe64Magic = 0x20B;
constexpr std::uint32_t kSectionWritableMask = 0x80000000u;
constexpr unsigned long kExceptionAccessViolation = 0xC0000005ul;
constexpr int kExceptionContinueSearch = 0;
constexpr int kExceptionExecuteHandler = 1;

extern PeDosHeader g_currentImageHeader;  // current executable image header at RVA 0x0

extern "C" unsigned long __cdecl _exception_code();
extern "C" bool __cdecl __scrt_is_nonwritable_in_current_image(const void* a_target);  // compared: 0x15a77bc
