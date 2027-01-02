// Source exposure: mixed (community declarations; CrashLogger PDB names; other repository units; the pinned image listing; a sibling resemblance reported by the origin check).
// Code origin: original reconstruction from the pinned image listing; the scene graph walk is adapted as listed under Adapted bodies.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Adapted bodies: TraverseScenegraphGeometries and IsLightingProperty from the merged gamebryo/nimain/NiAVObject_14ed030.h; the walk reads the child in place, as in the merged NiAVObject_21e870.h
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140680000_6_o2.cpp:723 resembles TraverseScenegraphGeometries (reported by the origin check after drafting; nothing was adapted from it; CC0-1.0)
// BSGeometry, BSTriShape, BSShaderProperty, NiProperty: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT) EXE_RTTI; partial views, declared again because the merged skyrim_shared/forms/BGSDistantTreeBlock_50b050.h, which has the two shapes on the same scene graph types, leaves out their members, and the merged headers with the two properties bring their own scene graph types
// BSMultiIndexTriShape: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT) EXE_RTTI; declared again because the merged BSBatchRenderer_155f050.h, BSLightingShader_1549550.h and BSShaderAccumulator_151e9c0.h end it before the material members or leave them as bytes
// BSMaterialObject, DIRECTIONAL_DATA: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT) EXE_RTTI; declared again because the merged BSMaterialObject_1534110.h brings a NiProperty without run-time type information and a second NiPointer
// AsMultiIndexTriShape, AsSkinnedDecalTriShape, Unk_37, BSSkinnedDecalTriShape, altIndexBuffer, altPrimCount, materialProjection, additionalShaderProperty, useAdditionalTriList, materialParams, materialScale, normalDampener, unk1D4, triangleCount, vertexCount, modelBound, skinInstance, rendererData, unk20, vertexDesc, type: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); kept as plain data here
// falloffScale, falloffBias, noiseUVScale, materialUVScale, ProjectionDir, singlePassColor, singlePass, flags, directionalData, properties, EnsureLoaded, fadeNode: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); singlePassColor is a NiColor there
// NiRTTI_BSLightingShaderProperty: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// EShaderPropertyFlag8, kDecal, kSnow, SetFlags, a_flag, a_set: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); the enum is a byte there and 32 bits wide here
// BSVisitControl, kContinue, kStop, TraverseScenegraphGeometries, a_object: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); in a namespace there, where the walk takes a std::function
// SetAdditionalShaderProperty, unk34, ApplyMaterialVisitor, LayProperties, IsLightingProperty, IsLightingProperty::a_property, LargerOf, kSmallestScale, material, snow, shape, params, property, Visitor, a_visitor, visitResult, geometry, node, childCount, i, a_geometry, a_shape, a_material, a_snow, a_fadeNode, SetAdditionalShaderProperty::a_property, a_left, a_right, unknown30, unknown68, unknown1AC, unknown1B9, unknown1BA: GUESS(low)
// NiAVObject, NiNode, NiObjectNET, NiRTTI, BSFadeNode: from gamebryo/nimain/NiAVObject_193770.h; NiPointer: from NiPointer_1ff8e0.h there; NiColorA: from NiColorA.h there; NiPoint3: from NiPoint3_2dfa60.h there; BSTArray: from bscore/BSTArray_3ac6e0.h; all labelled there
#pragma once

#include <cstddef>
#include <cstdint>

#include "bscore/BSTArray_3ac6e0.h"
#include "gamebryo/nimain/NiAVObject_193770.h"
#include "gamebryo/nimain/NiColorA.h"
#include "gamebryo/nimain/NiPointer_1ff8e0.h"

class BSMultiIndexTriShape;
class BSSkinnedDecalTriShape;

// The type record of the lighting shader property.
extern const NiRTTI NiRTTI_BSLightingShaderProperty;  // data at 0x33d49d8

class NiProperty : public NiObjectNET
{
};

// Partial view: its virtual functions are left out.
class BSShaderProperty : public NiProperty
{
public:
    enum class EShaderPropertyFlag8 : std::uint32_t
    {
        kDecal = 26,
        kSnow = 60
    };

    void SetFlags(EShaderPropertyFlag8 a_flag, bool a_set);  // callee at 0x14e7ef0

    std::uint8_t unknown30[0x30];  // 30
    BSFadeNode*  fadeNode;         // 60
    std::uint8_t unknown68[0x20];  // 68
};
static_assert(offsetof(BSShaderProperty, fadeNode) == 0x60, "BSShaderProperty::fadeNode offset");
static_assert(sizeof(BSShaderProperty) == 0x88, "BSShaderProperty size");

class BSGeometry : public NiAVObject
{
public:
    virtual BSMultiIndexTriShape*   AsMultiIndexTriShape();    // 35
    virtual BSSkinnedDecalTriShape* AsSkinnedDecalTriShape();  // 36
    virtual void                    Unk_37();                  // 37

    float         modelBound[4];  // 110, a place and a radius
    NiProperty*   properties[2];  // 120, counted
    void*         skinInstance;   // 130
    void*         rendererData;   // 138
    std::uint64_t unk20;          // 140
    std::uint64_t vertexDesc;     // 148
    std::uint8_t  type;           // 150
};
static_assert(sizeof(BSGeometry) == 0x158, "BSGeometry size");

class BSTriShape : public BSGeometry
{
public:
    std::uint16_t triangleCount;  // 158
    std::uint16_t vertexCount;    // 15A
};
static_assert(sizeof(BSTriShape) == 0x160, "BSTriShape size");

// A shape that can be drawn a second time with the property of a material object over it.
class BSMultiIndexTriShape : public BSTriShape
{
public:
    // Gives the shape a copy of a shader property as its additional one.
    void SetAdditionalShaderProperty(NiProperty* a_property);  // callee at 0x1575320

    void*                       altIndexBuffer;            // 160
    std::uint32_t               altPrimCount;              // 168
    float                       materialProjection[4][4];  // 16C
    std::uint32_t               unknown1AC;                // 1AC
    NiPointer<BSShaderProperty> additionalShaderProperty;  // 1B0
    std::uint8_t                useAdditionalTriList;      // 1B8
    std::uint8_t                unknown1B9;                // 1B9
    std::uint16_t               unknown1BA;                // 1BA
    NiColorA                    materialParams;            // 1BC
    float                       materialScale;             // 1CC
    float                       normalDampener;            // 1D0
    std::uint32_t               unk1D4;                    // 1D4
};
static_assert(offsetof(BSMultiIndexTriShape, additionalShaderProperty) == 0x1B0, "BSMultiIndexTriShape::additionalShaderProperty offset");
static_assert(sizeof(BSMultiIndexTriShape) == 0x1D8, "BSMultiIndexTriShape size");

// Shader properties that are laid over a model, together with the direction they come from.
class BSMaterialObject
{
public:
    struct DIRECTIONAL_DATA
    {
        float         falloffScale;        // 00
        float         falloffBias;         // 04
        float         noiseUVScale;        // 08
        float         materialUVScale;     // 0C
        NiPoint3      ProjectionDir;       // 10
        float         normalDampener;      // 1C
        float         singlePassColor[3];  // 20
        std::int32_t  singlePass;          // 2C
        std::uint32_t flags;               // 30
        std::uint32_t unk34;               // 34
    };
    static_assert(sizeof(DIRECTIONAL_DATA) == 0x38, "DIRECTIONAL_DATA size");

    virtual ~BSMaterialObject();  // 00
    virtual void EnsureLoaded();  // 01

    DIRECTIONAL_DATA                directionalData;  // 08
    BSTArray<NiPointer<NiProperty>> properties;       // 40
};
static_assert(offsetof(BSMaterialObject, properties) == 0x40, "BSMaterialObject::properties offset");
static_assert(sizeof(BSMaterialObject) == 0x58, "BSMaterialObject size");

// Whether a scene graph visit carries on or ends.
enum class BSVisitControl : std::uint32_t
{
    kContinue = 0,
    kStop = 1
};

// Calls the visitor on every geometry at or below an object, depth first, until a visitor asks to stop.
// The merged gamebryo/nimain/BSFadeNode_1533fc0.h calls the function for ApplyMaterialVisitor by the name Function1534900
// and that visitor FadeNodeRequest.
template <class Visitor>
BSVisitControl TraverseScenegraphGeometries(NiAVObject* a_object, Visitor& a_visitor);  // compared: 0x1534900, for ApplyMaterialVisitor

template <class Visitor>
BSVisitControl TraverseScenegraphGeometries(NiAVObject* a_object, Visitor& a_visitor)
{
    BSVisitControl visitResult = BSVisitControl::kContinue;
    if (a_object) {
        BSGeometry* geometry = a_object->AsGeometry();
        if (geometry) {
            visitResult = a_visitor(geometry);
        } else {
            NiNode* node = a_object->AsNode();
            if (node) {
                const std::uint32_t childCount = node->children._freeIdx;
                for (std::uint32_t i = 0; i < childCount && visitResult != BSVisitControl::kStop; ++i) {
                    visitResult = TraverseScenegraphGeometries(node->children._data[i].get(), a_visitor);
                }
            }
        }
    }
    return visitResult;
}

// Whether a property is exactly a lighting shader property.
inline bool IsLightingProperty(const NiProperty* a_property)
{
    return a_property->GetRTTI() == &NiRTTI_BSLightingShaderProperty;
}

// Lays a material object over every shape below an object that can be drawn twice.
struct ApplyMaterialVisitor
{
    // Handles one geometry; the walk always goes on.
    BSVisitControl operator()(BSGeometry* a_geometry) const
    {
        BSMultiIndexTriShape* shape = a_geometry->AsMultiIndexTriShape();
        if (shape) {
            LayProperties(shape, material, snow, fadeNode);
            NiColorA params = shape->materialParams;
            params.red = material->directionalData.falloffScale;
            params.green = material->directionalData.falloffBias;
            params.blue = 1.0f / material->directionalData.noiseUVScale;
            shape->materialParams = params;
            shape->materialScale = LargerOf(1.0f / material->directionalData.materialUVScale, kSmallestScale);
            shape->normalDampener = material->directionalData.normalDampener;
        }
        return BSVisitControl::kContinue;
    }

    // Gives the shape the lighting shader properties of a material object; the last one stays.
    static void LayProperties(BSMultiIndexTriShape* a_shape, BSMaterialObject* a_material, bool a_snow, BSFadeNode* a_fadeNode)
    {
        a_material->EnsureLoaded();
        for (NiPointer<NiProperty>& property : a_material->properties) {
            if (property && IsLightingProperty(property.get())) {
                a_shape->SetAdditionalShaderProperty(property.get());
                a_shape->additionalShaderProperty->fadeNode = a_fadeNode;
                a_shape->additionalShaderProperty->SetFlags(BSShaderProperty::EShaderPropertyFlag8::kDecal, true);
                a_shape->additionalShaderProperty->SetFlags(BSShaderProperty::EShaderPropertyFlag8::kSnow, a_snow);
            }
        }
    }

    static constexpr float kSmallestScale = 0.0001f;

    static float LargerOf(float a_left, float a_right) { return a_left > a_right ? a_left : a_right; }

    BSMaterialObject* material;  // 00
    BSFadeNode*       fadeNode;  // 08
    bool              snow;      // 10
};
static_assert(sizeof(ApplyMaterialVisitor) == 0x18, "ApplyMaterialVisitor size");
