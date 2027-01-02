// Source exposure: binary-analysis (pinned image listing only; standalone stand-in types).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// 0x152de80 Function152de80
// Adapted bodies: none
#include "FreeFunction_152de80.h"

#include <cstring>

namespace
{
    // Binds a texture resource into a shader slot and marks it modified on change.
    inline void SetTexture(std::uint32_t a_slot, void* a_resource)
    {
        if (g_textures_152de80[a_slot] != a_resource) {
            g_textures_152de80[a_slot] = a_resource;
            g_textureModified_152de80 |= (1u << a_slot);
        }
    }

    // Updates the sampler address mode for a texture slot when changed.
    inline void SetTextureAddressMode(std::uint32_t a_slot, std::uint32_t a_mode)
    {
        if (g_textureAddressMode_152de80[a_slot] != a_mode) {
            g_textureAddressMode_152de80[a_slot] = a_mode;
            g_samplerModified_152de80 |= (1u << a_slot);
        }
    }

    // Updates the sampler filter mode for a texture slot when changed.
    inline void SetTextureFilterMode(std::uint32_t a_slot, std::uint32_t a_mode)
    {
        if (g_textureFilterMode_152de80[a_slot] != a_mode) {
            g_textureFilterMode_152de80[a_slot] = a_mode;
            g_samplerModified_152de80 |= (1u << a_slot);
        }
    }
}

// Uploads geometry shader constants and binds the active textures for the render pass.
void Function152de80(Shader_152de80* a_this, RenderPass_152de80* a_pass, std::uint32_t)
{
    VertexShader_152de80* const vs = g_currentVertexShader_152de80;
    PixelShader_152de80* const  ps = g_currentPixelShader_152de80;
    ConstantGroup_152de80&      vertexGroup = vs->constantGroups[2];
    ConstantGroup_152de80&      pixelGroup = ps->constantGroups[2];

    vertexGroup.Map();
    pixelGroup.Map();

    const std::uint32_t mode = a_this->mode;

    Matrix4x4_152de80 world;
    Function15170c0(&world, &a_pass->geometry->world);
    D3DXMatrixMultiplyTranspose(&vertexGroup.data[vs->constantTable[0]], &world, &g_viewProjection_152de80);

    float* const                  vVec = &vertexGroup.data[vs->constantTable[1]];
    float&                        vParam = vertexGroup.data[vs->constantTable[2]];
    float&                        pAlpha = pixelGroup.data[ps->constantTable[0]];
    ShaderProperty_152de80* const prop = a_pass->shaderProperty;

    float alpha = (*prop->alphaPtr) * prop->fadeAlpha * g_alphaScale_152de80;
    if (mode == 1) {
        alpha *= g_modeAlphaScale_152de80 * g_modeFactor_152de80;
    }

    pAlpha = alpha;
    vParam = g_vertexParam_152de80;
    std::memcpy(vVec, &g_vertexVec_152de80, sizeof(Float4_152de80));

    vertexGroup.Unmap();
    pixelGroup.Unmap();

    g_context_152de80->VSSetConstantBuffers(2, 1, &vertexGroup.buffer);
    g_context_152de80->PSSetConstantBuffers(2, 1, &pixelGroup.buffer);

    if (mode == 1) {
        SetTexture(2, prop->tex2->rendererTexture ? prop->tex2->rendererTexture->resource : nullptr);
        SetTextureAddressMode(2, 0);
        SetTextureFilterMode(2, 1);
    } else {
        SetTexture(0, prop->tex0->rendererTexture ? prop->tex0->rendererTexture->resource : nullptr);
        SetTextureAddressMode(0, 0);
        SetTextureFilterMode(0, 1);
        SetTexture(1, prop->tex1->rendererTexture ? prop->tex1->rendererTexture->resource : nullptr);
        SetTextureAddressMode(1, 0);
        SetTextureFilterMode(1, 1);
    }
}
