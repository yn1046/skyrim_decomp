// Source exposure: binary-analysis (pinned image listing only; standalone stand-in types).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// MappedBuffer_152de80, DeviceContext_152de80, ConstantGroup_152de80, VertexShader_152de80, PixelShader_152de80, NiTransform_152de80, Matrix4x4_152de80, Float4_152de80, Geometry_152de80, RendererTexture_152de80, TextureHolder_152de80, ShaderProperty_152de80, RenderPass_152de80, Shader_152de80, g_context_152de80, g_currentVertexShader_152de80, g_currentPixelShader_152de80, g_viewProjection_152de80, g_alphaScale_152de80, g_modeAlphaScale_152de80, g_modeFactor_152de80, g_vertexParam_152de80, g_vertexVec_152de80, g_textureModified_152de80, g_samplerModified_152de80, g_textureAddressMode_152de80, g_textureFilterMode_152de80, g_textures_152de80, Function15170c0, D3DXMatrixMultiplyTranspose, Function152de80, Slot00..Slot16, unk00..unkA8: GUESS(low) STANDIN
#pragma once

#include <cstddef>
#include <cstdint>

struct MappedBuffer_152de80
{
    void*         data;      // 00
    std::uint32_t rowPitch;  // 08
    std::uint32_t depthPitch;  // 0C
};

struct DeviceContext_152de80
{
    virtual void         Slot00();
    virtual void         Slot01();
    virtual void         Slot02();
    virtual void         Slot03();
    virtual void         Slot04();
    virtual void         Slot05();
    virtual void         Slot06();
    virtual void         VSSetConstantBuffers(std::uint32_t a_slot, std::uint32_t a_count, void* const* a_buffers);  // 38
    virtual void         Slot08();
    virtual void         Slot09();
    virtual void         Slot10();
    virtual void         Slot11();
    virtual void         Slot12();
    virtual void         Slot13();
    virtual std::int32_t Map(void* a_resource, std::uint32_t a_subresource, std::uint32_t a_mapType,
                             std::uint32_t a_flags, MappedBuffer_152de80* a_mapped);  // 70
    virtual void         Unmap(void* a_resource, std::uint32_t a_subresource);        // 78
    virtual void         PSSetConstantBuffers(std::uint32_t a_slot, std::uint32_t a_count, void* const* a_buffers);  // 80
};

extern DeviceContext_152de80* g_context_152de80;  // global at 0x3331f30

struct ConstantGroup_152de80
{
    static constexpr std::uint32_t kWriteDiscard = 4;

    void Map()
    {
        if (buffer) {
            MappedBuffer_152de80 mapped;
            g_context_152de80->Map(buffer, 0, kWriteDiscard, 0, &mapped);
            data = static_cast<float*>(mapped.data);
        }
    }

    void Unmap()
    {
        if (buffer) {
            g_context_152de80->Unmap(buffer, 0);
        }
    }

    void*  buffer;  // 00
    float* data;    // 08
};
static_assert(sizeof(ConstantGroup_152de80) == 0x10, "ConstantGroup_152de80 size");

struct VertexShader_152de80
{
    std::uint8_t          unk00[0x18];       // 00
    ConstantGroup_152de80 constantGroups[3]; // 18
    std::uint8_t          unk48[0x8];        // 48
    std::uint8_t          constantTable[3];  // 50
};
static_assert(offsetof(VertexShader_152de80, constantGroups) == 0x18, "VertexShader_152de80::constantGroups");
static_assert(offsetof(VertexShader_152de80, constantTable) == 0x50, "VertexShader_152de80::constantTable");

struct PixelShader_152de80
{
    std::uint8_t          unk00[0x10];       // 00
    ConstantGroup_152de80 constantGroups[3]; // 10
    std::uint8_t          constantTable[1];  // 40
};
static_assert(offsetof(PixelShader_152de80, constantGroups) == 0x10, "PixelShader_152de80::constantGroups");
static_assert(offsetof(PixelShader_152de80, constantTable) == 0x40, "PixelShader_152de80::constantTable");

struct NiTransform_152de80
{
    float rotate[3][3];  // 00
    float translate[3];  // 24
    float scale;         // 30
};
static_assert(sizeof(NiTransform_152de80) == 0x34, "NiTransform_152de80 size");

struct alignas(16) Matrix4x4_152de80
{
    float m[4][4];  // 00
};
static_assert(sizeof(Matrix4x4_152de80) == 0x40, "Matrix4x4_152de80 size");

struct Float4_152de80
{
    float v[4];  // 00
};
static_assert(sizeof(Float4_152de80) == 0x10, "Float4_152de80 size");

struct Geometry_152de80
{
    std::uint8_t        unk00[0x7C];  // 00
    NiTransform_152de80 world;        // 7C
};
static_assert(offsetof(Geometry_152de80, world) == 0x7C, "Geometry_152de80::world");

struct RendererTexture_152de80
{
    std::uint8_t unk00[0x10];  // 00
    void*        resource;     // 10
};

struct TextureHolder_152de80
{
    std::uint8_t             unk00[0x48];      // 00
    RendererTexture_152de80* rendererTexture;  // 48
};

struct ShaderProperty_152de80
{
    std::uint8_t           unk00[0x30];  // 00
    float                  fadeAlpha;    // 30
    std::uint8_t           unk34[0x54];  // 34
    TextureHolder_152de80* tex0;         // 88
    TextureHolder_152de80* tex1;         // 90
    TextureHolder_152de80* tex2;         // 98
    std::uint8_t           unkA0[0x8];   // A0
    float*                 alphaPtr;     // A8
};
static_assert(offsetof(ShaderProperty_152de80, fadeAlpha) == 0x30, "ShaderProperty_152de80::fadeAlpha");
static_assert(offsetof(ShaderProperty_152de80, tex0) == 0x88, "ShaderProperty_152de80::tex0");
static_assert(offsetof(ShaderProperty_152de80, tex2) == 0x98, "ShaderProperty_152de80::tex2");
static_assert(offsetof(ShaderProperty_152de80, alphaPtr) == 0xA8, "ShaderProperty_152de80::alphaPtr");

struct RenderPass_152de80
{
    void*                   shader;          // 00
    ShaderProperty_152de80* shaderProperty;  // 08
    Geometry_152de80*       geometry;        // 10
};

struct Shader_152de80
{
    std::uint8_t  unk00[0x90];  // 00
    std::uint32_t mode;         // 90
};
static_assert(offsetof(Shader_152de80, mode) == 0x90, "Shader_152de80::mode");

extern VertexShader_152de80*  g_currentVertexShader_152de80;  // global at 0x20cff48
extern PixelShader_152de80*   g_currentPixelShader_152de80;   // global at 0x20cff50
extern const Matrix4x4_152de80 g_viewProjection_152de80;      // global at 0x20d0030
extern float                  g_alphaScale_152de80;           // global at 0x20d6d9c
extern float                  g_modeAlphaScale_152de80;       // global at 0x20d6d98
extern float                  g_modeFactor_152de80;           // global at 0x3435c10
extern float                  g_vertexParam_152de80;          // global at 0x3435c14
extern Float4_152de80         g_vertexVec_152de80;            // global at 0x3435c20
extern std::uint32_t          g_textureModified_152de80;      // global at 0x20cfc04
extern std::uint32_t          g_samplerModified_152de80;      // global at 0x20cfc08
extern std::uint32_t          g_textureAddressMode_152de80[16];  // global at 0x20cfcbc
extern std::uint32_t          g_textureFilterMode_152de80[16];   // global at 0x20cfcfc
extern void*                  g_textures_152de80[16];         // global at 0x20cfd40

void             Function15170c0(Matrix4x4_152de80* a_out, const NiTransform_152de80* a_transform);  // callee at 0x15170c0
extern "C" void* D3DXMatrixMultiplyTranspose(void* a_out, const void* a_first, const void* a_second);  // thunk at 0x15a9c9c

void Function152de80(Shader_152de80* a_this, RenderPass_152de80* a_pass, std::uint32_t a_renderFlags);  // compared: 0x152de80
