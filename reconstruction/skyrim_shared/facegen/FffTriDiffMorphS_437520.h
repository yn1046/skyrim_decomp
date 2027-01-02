// Source exposure: mixed (the pinned image listing; the 2013 linker map; CrashLogger PDB names; community declarations; the Fallout 4 sibling decompilation, for one name of an included header; a sibling symbol map).
// Code origin: original reconstruction from the pinned image listing; names as labelled below.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// FffTriDiffMorphS: SYMBOLS(tesv-2013-map) STANDIN; a partial view
// ApplyMorphWeight: CRASHLOGGER_PDB(59818@2026.10.24); listed under BSFaceGenMorphDataHead there, but the members that the function reads are those of one difference morph
// ApplyMorphWeightToShape, MorphDeltas, MorphDeltas::first, MorphDeltas::vertexCount, MorphDeltas::End, kValuesPerVertex, GetDeltas, GetRuns: GUESS(low)
// FffTriDiffMorphS::unk00, FffTriDiffMorphS::kind, FffTriDiffMorphS::deltas, FffTriDiffMorphS::scale, FffTriDiffMorphS::vertexCount, FffTriDiffMorphS::destVertexCount, FffTriDiffMorphS::runCount: GUESS(low)
// NiObjectNET, NiObjectNET::extra, NiObjectNET::extraDataSize: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT) STANDIN
// NiAVObject, NiAVObject::GetExtraDataByName, NiAVObject::collisionObject: CRASHLOGGER_PDB(59818@2026.10.24) STANDIN
// NiObjectNET::unk00, NiAVObject::unk30, a_object, a_geometry, a_weight, a_accessor, a_first, a_vertexCount, a_key: GUESS(low)
// BSTArray: from bscore/BSTArray.h, labelled there
// BSFaceGenBaseMorphExtraData, CompactingStoreAccessor, BSGeometry, NiPoint3, BSFixedString, NiExtraData, g_baseMorphDataName31e76a8: from BSFaceGenBaseMorphExtraData_438a50.h, labelled there
// Adapted bodies: none
#pragma once

#include <cstddef>
#include <cstdint>

#include "../../bscore/BSTArray.h"
#include "BSFaceGenBaseMorphExtraData_438a50.h"

class NiCollisionObject;

// Partial views, as in gamebryo/nimain/NiAVObject_eeae90.h. That header cannot be included here: it defines
// BSFixedString and NiExtraData again.
class NiObjectNET
{
public:
    std::uint8_t  unk00[0x20];    // 00
    NiExtraData** extra;          // 20
    std::uint16_t extraDataSize;  // 28
};
static_assert(offsetof(NiObjectNET, extra) == 0x20, "extra offset");
static_assert(offsetof(NiObjectNET, extraDataSize) == 0x28, "extraDataSize offset");

class NiAVObject : public NiObjectNET
{
public:
    NiExtraData* GetExtraDataByName(const BSFixedString& a_key) const;  // callee at 0xeeae90

    std::uint8_t       unk30[0x10];      // 30
    NiCollisionObject* collisionObject;  // 40
};
static_assert(offsetof(NiAVObject, collisionObject) == 0x40, "collisionObject offset");

inline BSFaceGenBaseMorphExtraData* BSFaceGenBaseMorphExtraData::Get(const NiAVObject* a_object)
{
    return a_object ? static_cast<BSFaceGenBaseMorphExtraData*>(a_object->GetExtraDataByName(g_baseMorphDataName31e76a8)) : nullptr;
}

// The differences of a morph, given by the first value and the number of vertices.
class MorphDeltas
{
public:
    // x, y and z
    static constexpr std::uint32_t kValuesPerVertex = 3;

    MorphDeltas(const std::int16_t* a_first, std::uint32_t a_vertexCount) : first(a_first), vertexCount(a_vertexCount) {}

    // The place after the last value.
    const std::int16_t* End() const { return first + vertexCount * kValuesPerVertex; }

private:
    const std::int16_t* first;        // 00
    std::uint32_t       vertexCount;  // 08
};

// guess: one difference morph of a head part. The merged view in FffTriFileDataS_15a4f50.h names the members at 30 and 34
// the other way round; here 30 is compared with the number of vertices of the mesh, and 34 counts the runs.
struct FffTriDiffMorphS
{
    void ApplyMorphWeight(NiAVObject* a_object, float a_weight) const;           // compared: 0x437520
    void ApplyMorphWeightToShape(BSGeometry* a_geometry, float a_weight) const;  // compared: 0x437050

    // The differences, or null when there are none. The accessor is not used.
    const std::int16_t* GetDeltas(CompactingStoreAccessor&) const
    {
        return deltas.size != 0 ? static_cast<const std::int16_t*>(deltas.data) : nullptr;
    }

    // The run lengths, which stand in the same array behind the differences.
    const std::int8_t* GetRuns(CompactingStoreAccessor& a_accessor) const
    {
        const std::int16_t* const values = GetDeltas(a_accessor);
        return values ? reinterpret_cast<const std::int8_t*>(MorphDeltas(values, vertexCount).End()) : nullptr;
    }

    void*                  unk00;            // 00
    std::uint8_t           kind;             // 08; the callers pick the function for a morph by it
    BSTArray<std::int16_t> deltas;           // 10
    float                  scale;            // 28
    std::uint32_t          vertexCount;      // 2C
    std::uint32_t          destVertexCount;  // 30
    std::uint32_t          runCount;         // 34
};
static_assert(offsetof(FffTriDiffMorphS, deltas) == 0x10, "FffTriDiffMorphS::deltas offset");
static_assert(offsetof(FffTriDiffMorphS, scale) == 0x28, "FffTriDiffMorphS::scale offset");
static_assert(offsetof(FffTriDiffMorphS, vertexCount) == 0x2C, "FffTriDiffMorphS::vertexCount offset");
static_assert(offsetof(FffTriDiffMorphS, destVertexCount) == 0x30, "FffTriDiffMorphS::destVertexCount offset");
static_assert(offsetof(FffTriDiffMorphS, runCount) == 0x34, "FffTriDiffMorphS::runCount offset");
static_assert(sizeof(FffTriDiffMorphS) == 0x38, "FffTriDiffMorphS size");
