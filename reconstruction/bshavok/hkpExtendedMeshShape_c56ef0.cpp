// Source exposure: mixed (the pinned image listing, its run-time type information and its class descriptions; through hkpExtendedMeshShape_c56dc0.h, the sources named there).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// Recipe: reconstruction/recipes/msvc-19.00.23918-o2-noeh-reconstruction.json
// 0xc56ef0 hkpExtendedMeshShape::hkpExtendedMeshShape
// CI hash: 0xc56ef0 ??0hkpExtendedMeshShape@@QEAA@PEBVhkpMeshShape@@@Z
// Adapted bodies: none
#include "hkpExtendedMeshShape_c56ef0.h"

// Takes over the parts of an older mesh shape. The triangle data stay where they are; a single part uses the room
// inside the shape.
hkpExtendedMeshShape::hkpExtendedMeshShape(const hkpMeshShape* a_mesh) :
    hkpShapeCollection(kExtendedMeshShape, CollectionType::kExtendedMesh)
{
    const hkpMeshShape& mesh = *a_mesh;
    triangleRadius = mesh.radius;
    numBitsForSubpartIndex = mesh.numBitsForSubpartIndex;
    weldingType = mesh.weldingType;
    weldingInfo = mesh.weldingInfo;

    const int numSubparts = mesh.subparts._size;
    if (numSubparts == 1) {
        trianglesSubparts.setDataUserFree(&embeddedTrianglesSubpart, 1, 1);
    } else {
        trianglesSubparts.setSize(numSubparts);
    }

    defaultCollisionFilterInfo = 0;
    hkArray<TrianglesSubpart>& to = trianglesSubparts;
    for (int i = 0; i < mesh.subparts._size; ++i) {
        to[i].numTriangleShapes = mesh.subparts[i].numTriangles;
        to[i].materialIndexBase = mesh.subparts[i].materialIndexBase;
        to[i].materialIndexStriding = static_cast<std::uint8_t>(mesh.subparts[i].materialIndexStriding);
        to[i].materialIndexStridingType = mesh.subparts[i].materialIndexStridingType;
        to[i].materialBase = mesh.subparts[i].materialBase;
        to[i].materialStriding = static_cast<std::uint16_t>(mesh.subparts[i].materialStriding);
        to[i].numMaterials = static_cast<std::uint16_t>(mesh.subparts[i].numMaterials);
        to[i].vertexBase = mesh.subparts[i].vertexBase;
        to[i].vertexStriding = static_cast<std::uint16_t>(mesh.subparts[i].vertexStriding);
        to[i].numVertices = mesh.subparts[i].numVertices;
        to[i].indexBase = mesh.subparts[i].indexBase;
        to[i].stridingType = mesh.subparts[i].stridingType;
        to[i].indexStriding = static_cast<std::uint16_t>(mesh.subparts[i].indexStriding);
        to[i].triangleOffset = mesh.subparts[i].triangleOffset;
        to[i].extrusion.setZero();
        to[i].flipAlternateTriangles = static_cast<std::int8_t>(mesh.subparts[i].flipAlternateTriangles);
        to[i].transform = hkQsTransform::getIdentity();
    }

    recalculateAabbExtents();
    cachedNumChildShapes = CountChildShapes_b3e6b0(this);
}
