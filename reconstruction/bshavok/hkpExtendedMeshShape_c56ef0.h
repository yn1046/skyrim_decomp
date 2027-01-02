// Source exposure: mixed (the pinned image listing, its run-time type information and its class descriptions; through hkpExtendedMeshShape_c56dc0.h, the sources named there).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// hkpMeshShape: EXE_RTTI STANDIN; only what this function needs is declared
// Subpart, vertexBase, vertexStriding, numVertices, indexBase, stridingType, materialIndexStridingType, indexStriding, flipAlternateTriangles, numTriangles, materialIndexBase, materialIndexStriding, materialBase, materialStriding, numMaterials, triangleOffset: GUESS(low); the offsets are from the listing, most names as in bshavok/hkpMeshShapeSubpart_c55ff0.h
// scaling, numBitsForSubpartIndex, subparts, weldingInfo, weldingType, radius: GUESS(low)
// CountChildShapes_b3e6b0, a_container: GUESS(low)
// hkpExtendedMeshShape, hkpShapeCollection, hkpShapeContainer, hkArray, hkVector4, hkQsTransform: declared and labelled in the included headers
#pragma once

#include <cstddef>
#include <cstdint>

#include "hkpExtendedMeshShape_c56dc0.h"

// The older mesh shape, which keeps its parts in another form.
class hkpMeshShape : public hkpShapeCollection
{
public:
    struct Subpart
    {
        const void*  vertexBase;                 // 00
        std::int32_t vertexStriding;             // 08
        std::int32_t numVertices;                // 0C
        const void*  indexBase;                  // 10
        std::int8_t  stridingType;               // 18
        std::int8_t  materialIndexStridingType;  // 19
        std::int32_t indexStriding;              // 1C
        std::int32_t flipAlternateTriangles;     // 20
        std::int32_t numTriangles;               // 24
        void*        materialIndexBase;          // 28
        std::int32_t materialIndexStriding;      // 30
        void*        materialBase;               // 38
        std::int32_t materialStriding;           // 40
        std::int32_t numMaterials;               // 44
        std::int32_t triangleOffset;             // 48
    };
    static_assert(sizeof(Subpart) == 0x50, "Subpart size");

    hkVector4              scaling;                 // 30
    std::int32_t           numBitsForSubpartIndex;  // 40
    hkArray<Subpart>       subparts;                // 48
    hkArray<std::uint16_t> weldingInfo;             // 58
    std::uint8_t           weldingType;             // 68
    float                  radius;                  // 6C
};
static_assert(offsetof(hkpMeshShape, radius) == 0x6C, "radius offset");

// Walks the keys of a container and counts them.
std::int32_t CountChildShapes_b3e6b0(const hkpShapeContainer* a_container);  // callee at 0xb3e6b0
