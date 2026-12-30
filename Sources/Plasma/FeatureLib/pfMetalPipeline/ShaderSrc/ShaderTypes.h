/*==LICENSE==*

CyanWorlds.com Engine - MMOG client, server and tools
Copyright (C) 2011  Cyan Worlds, Inc.

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see <http://www.gnu.org/licenses/>.

Additional permissions under GNU GPL version 3 section 7

If you modify this Program, or any covered work, by linking or
combining it with any of RAD Game Tools Bink SDK, Autodesk 3ds Max SDK,
NVIDIA PhysX SDK, Microsoft DirectX SDK, OpenSSL library, Independent
JPEG Group JPEG library, Microsoft Windows Media SDK, or Apple QuickTime SDK
(or a modified version of those libraries),
containing parts covered by the terms of the Bink SDK EULA, 3ds Max EULA,
PhysX SDK EULA, DirectX SDK EULA, OpenSSL and SSLeay licenses, IJG
JPEG Library README, Windows Media SDK EULA, or QuickTime SDK EULA, the
licensors of this Program grant you additional
permission to convey the resulting work. Corresponding Source for a
non-source form of such a combination shall include the source code for
the parts of OpenSSL and IJG JPEG Library used as well as that of the covered
work.

You can contact Cyan Worlds, Inc. by email legal@cyan.com
 or by snail mail at:
      Cyan Worlds, Inc.
      14617 N Newport Hwy
      Mead, WA   99021

*==LICENSE==*/

#ifndef ShaderTypes_h
#define ShaderTypes_h

#include <simd/simd.h>

#ifndef __METAL_VERSION__
#include <type_traits>

typedef _Float16 half;
typedef __attribute__((__ext_vector_type__(2))) half half2;
typedef __attribute__((__ext_vector_type__(3))) half half3;
typedef __attribute__((__ext_vector_type__(4))) half half4;
#else
#include <metal_stdlib>
using namespace metal;
#endif

#if !defined(__METAL_VERSION__) && defined(METAL_3_SDK)
// Declaration of texture2d for when this header is imported to
// the renderer. Borrowed from Apple sample code.
template <typename T>
class texture2d : public MTL::ResourceID
{
public:
    texture2d(MTL::ResourceID v) : MTL::ResourceID(v) {}
};

template <typename T>
class texture3d : public MTL::ResourceID
{
public:
    texture3d(MTL::ResourceID v) : MTL::ResourceID(v) {}
};

class sampler : public MTL::ResourceID
{
public:
    sampler(MTL::ResourceID v) : MTL::ResourceID(v) {}
};

#define DEVICE

#else

#define DEVICE device

#endif

enum plMetalShaderArgument
{
    /// Material State
    VertexShaderArgumentFixedFunctionUniforms = 2,
    /// Uniform table for Plasma dynamic shaders
    VertexShaderArgumentMaterialShaderUniforms = 3,
    /// Light Table
    ShaderLights = 4,
    /// Material properties for vertex lighting
    VertexShaderArgumentMaterialLighting = 5,
    /// Blend matrix for GPU side animation blending
    VertexShaderArgumentBlendMatrix1 = 6,
    /// Describes the state of a shadow caster for shadow cast shader
    VertexShaderArgumentShadowState = 9,
    /// Table of active light indices/strengths for the material to be rendered
    ShaderActiveLights = 12,
    /// Count of the active lights for the material to be rendered
    ShaderActiveLightCount = 13,
    /// Bump/normal mapping information
    BumpState = 14,

    // FIXME: Plate shader is using a hardcoded argument in slot 1
    /// Texture is a legacy argument for the simpler plate shader
    FragmentShaderArgumentTexture = 1,
    /// Fragment uniforms
    FragmentShaderArgumentShadowCastUniforms = 5,
    // FIXME: Plate shader is using a hardcoded argument in slot 7
    /// Legacy argument buffer
    FragmentShaderArgumentUniforms = 7,
    /// Layer index of alpha for shadow fragment shader
    FragmentShaderArgumentShadowCastAlphaSrc = 8,
    /// Material properties for vertex lighting
    FragmentShaderArgumentMaterialLighting = 10,
    FragmentShaderLayers = 15,
};

enum plMetalVertexAttribute
{
    /// position of a vertex
    VertexAttributePosition                             = 0,
    /// UV of a vertex. Reserves IDs 1-8.
    VertexAttributeTexcoord                             = 1,
    /// Normal attribute of a vertex
    VertexAttributeNormal                               = 9,
    /// Color attribute of a vertex
    VertexAttributeColor                                = 10,
    /// Animation weight of a vertex
    VertexAttributeWeights                              = 11,
};

/// Arguments to the shader compiler to control output
enum plMetalFunctionConstant
{
    /// Numbrer of UVs in the FVF vertex layout.
    FunctionConstantNumUVs                              = 0,
    /// Number of layers the shader will need to render
    FunctionConstantNumLayers                           = 1,
    /// Source type of the material texture. Metal needs to know if the texture will
    /// be cubic or 2D in advance.  Eight values reserved.
    FunctionConstantSources                             = 2,
    /// Blend modes for each of the layers.
    FunctionConstantBlendModes                          = 10,
    /// Render flags for each layer. Eight values reserved.
    FunctionConstantLayerFlags                          = 18,
    /// Numbrer of weights in the FVF vertex layout.
    FunctionConstantNumWeights                          = 26,
    /// Per pixel lighting enable flag
    FunctionConstantPerPixelLighting                    = 27,
    FunctionConstantNumBumpMaps                         = 28,
};

enum plMetalLayerPassType: uint8_t
{
    PassTypeTexture = 1,
    PassTypeCubicTexture = 2,
    PassTypeColor = 3
};

struct plMetalFragmentShaderArgumentBuffer
{
    __fp16 alphaThreshold;
};
#ifndef __METAL_VERSION__
static_assert(std::is_trivial_v<plMetalFragmentShaderArgumentBuffer>, "plMetalFragmentShaderArgumentBuffer must be a trivial type!");
#endif

struct plMetalShadowCastFragmentShaderArgumentBuffer
{
    bool pointLightCast;
};
#ifndef __METAL_VERSION__
static_assert(std::is_trivial_v<plMetalShadowCastFragmentShaderArgumentBuffer>, "plMetalShadowCastFragmentShaderArgumentBuffer must be a trivial type!");
#endif

struct plMetalShaderLightSource
{
    simd::float4 position;
    half4 ambient;
    half4 diffuse;
    half4 specular;
    simd::float3 direction;
    simd::float4 spotProps; // (falloff, theta, phi)
    __fp16 range;
    __fp16 constAtten;
    __fp16 linAtten;
    __fp16 quadAtten;
};

struct plMetalShaderActiveLight
{
    unsigned int index;
    __fp16 scale;
    
    plMetalShaderActiveLight(unsigned int indexIn, float scaleIn)
    {
        index = indexIn;
        scale = scaleIn;
    }
};
#ifndef __METAL_VERSION__
static_assert(std::is_trivial_v<plMetalShaderLightSource>, "plMetalShaderLightSource must be a trivial type!");
#endif

struct UVOutDescriptor
{
    uint32_t UVWSrc;
    matrix_float4x4 transform;
};
#ifndef __METAL_VERSION__
static_assert(std::is_trivial_v<UVOutDescriptor>, "UVOutDescriptor must be a trivial type!");
#endif

struct plMaterialLightingDescriptor
{
    half4 globalAmb;
    half3 ambientCol;
    uint8_t ambientSrc;
    half4 diffuseCol;
    uint8_t diffuseSrc;
    half3 emissiveCol;
    uint8_t emissiveSrc;
    half3 specularCol;
    uint8_t specularSrc;
    
    bool invertAlpha;
    
#ifndef __METAL_VERSION__
    bool operator==(const plMaterialLightingDescriptor& rhs) const
    {
        return memcmp(this, &rhs, sizeof(plMaterialLightingDescriptor)) == 0;
    }
#endif
};

struct VertexUniforms
{
    // transformation
    matrix_float4x4 projectionMatrix;
    matrix_float4x4 localToWorldMatrix;
    matrix_float4x4 cameraToWorldMatrix;
    matrix_float4x4 worldToCameraMatrix;

    uint8_t fogExponential;
    simd::float2 fogValues;
    half3 fogColor;

    UVOutDescriptor uvTransforms[8];
#ifdef __METAL_VERSION__
    float3 sampleLocation(size_t index, thread float3 *texCoords, const float4 cameraSpaceNormal, const float4 camPosition) constant;
    half4 calcFog(float4 camPosition) constant;
#endif
    
#ifndef __METAL_VERSION__
    bool operator==(const VertexUniforms& rhs) const
    {
        return memcmp(this, &rhs, sizeof(VertexUniforms)) == 0;
    }
#endif
};
#ifndef __METAL_VERSION__
static_assert(std::is_trivial_v<VertexUniforms>, "VertexUniforms must be a trivial type!");
#endif

struct plShadowState
{
    simd::float3 lightPosition;
    simd::float3 lightDirection;
    bool directional;
    float power;
    half opacity;
};
#ifndef __METAL_VERSION__
static_assert(std::is_trivial_v<plShadowState>, "plShadowState must be a trivial type!");
#endif

// Buffer layout for Metal 2 bump mapping encoding
typedef enum plMetalBumpMappingBufferLayout
{
    bumpMapDTangentIndexID,
    bumpMapTextureID,
    bumpMapSamplerID,
    bumpMapDScaleID
} plMetalBumpMappingBufferLayout;

// Buffer layout for Metal 2 layer encoding
typedef enum plMetalLayerBufferLayout
{
    layerTextureIndexID,
    layerTexture3DIndexID = 8,
    layerTextureSamplerID = 16
} plMetalLayerBufferLayout;

struct plMetalBumpmap
{
#if __METAL_VERSION__ >= 300 || defined(METAL_3_SDK)
    texture2d<half> bumpTexture;
    sampler         bumpTextureSampler;
#endif
    float       scale;
    simd::char2 dTangentIndex;
} __attribute__((aligned(4)));

struct plMetalLayer
{
#if __METAL_VERSION__ >= 300 || defined(METAL_3_SDK)
    texture2d<half> texture;
    texture3d<half> texture3D;
    sampler         sampler;
#endif
};

#endif /* ShaderTypes_h */

