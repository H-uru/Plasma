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

#include "ShaderTypes.h"

using namespace metal;

/*
 There are three tiers of argument buffer support depending on the
 host device:
 - Metal 2/Tier 1 devices: Tier 1 devices don't support pointer
 based indexing. Each layer has to be bound to a seperate uniform.
 Metal 2 also requires use of an encoder to a specialized type.
 - Metal 2/Tier 2 devices: Pointer based indexing is supported,
 so we can upload the entire array as a single buffer. But we need
 to use a specialized type to declare the buffer.
 - Metal 3 API/Tier 2 devices: Pointer based indexed is supported,
 and structs can be uploaded directly from the CPU without going
 through an encoder or specialization. We can import the C++ type
 directly from the same header.

 Each one of these tiers is more performant and extensible. I've
 defined implemenations for all of them in order to capture those
 gains on capable devices - and under the assumption older tiers
 can be dropped at some point.

 Tier 1 is mostly older Intel integrated GPUs. Once we drop support
 for those devices we can drop tier 1.

 The Metal 3 API is present on macOS 13.0 and higher. Once we drop
 support for older macOS versions we can drop Tier 2/Metal 2 code paths.

 Note: Metal 3 devices are all tier 2 - but the Metal 3 API still supports
 Metal 2 and tier 1 devices. Dropping tier 1 and the Metal 2/Tier 2 path
 are seperate decisions.
 */

//MARK: Layer argument buffers

// Metal 2 layer - with bind points for the encoder
// The Metal 3 type is the structure defined on
// the C++ side, so only the Metal 2 version is
// declared here.
struct plMetal2Layer
{
    texture2d<half> texture [[ id(layerTextureIndexID) ]];
    texture3d<half> texture3D [[ id(layerTexture3DIndexID) ]];
    sampler         sampler [[ id(layerTextureSamplerID) ]];
};

// Tier 1 layer - we can't declare a pointer indexed
// array. Have to declare a single buffer that contains
// an array. There are several downsides - we're not able
// to pull each layer as it's own type, and the array size
// has to be hardcoded.

struct plMetal2Tier1Layer
{
    array<texture2d<half>, 8> textures [[ id(layerTextureIndexID) ]];
    array<texture3d<half>, 8> textures3D [[ id(layerTexture3DIndexID) ]];
    array<sampler, 8>         samplers [[ id(layerTextureSamplerID) ]];
};

// Tier 2 passes can be declared as an unbounded buffer.
// Tier 1 passes can't be passed as a single buffer so a
// bind point will have to be declared for each. Limit
// tier 1 to eight layers a pass.
struct plMetal2Pass
{
#if SHADER_TIER == 2

    device plMetal2Layer* layers [[ buffer(FragmentShaderLayers) ]];

    constexpr device plMetal2Layer& layerAt( int index ) const
    {
        return layers[index];
    };
#else
    device plMetal2Tier1Layer* buffer [[ buffer(FragmentShaderLayers) ]];
#endif
};

// In Metal 3 - all we need to do for tier 2 is declare a buffer
// of `plMetalLayer` - the same type we share with C++.
#if __METAL_VERSION__ >= 300
struct plMetal3Pass
{
    device plMetalLayer *layers [[ buffer(FragmentShaderLayers) ]];

    constexpr device plMetalLayer& layerAt( int index ) const
    {
        return layers[index];
    };
};
#endif

#if __METAL_VERSION__ >= 300
typedef plMetal3Pass ShaderPassType;
typedef plMetalLayer ShaderLayerType;
#else
typedef plMetal2Pass ShaderPassType;
#if SHADER_TIER == 2
typedef plMetal2Layer ShaderLayerType;
#endif
#endif

// FragmentShaderArguments declares the full set of uniforms
// requires to support the materials system - along with the
// function to sample.
struct FragmentShaderArguments
{
    ShaderPassType pass;
    const constant plMetalFragmentShaderArgumentBuffer*     bufferedUniforms   [[ buffer(FragmentShaderArgumentUniforms)   ]];
    half4 sampleLayer(const size_t index, const half4 vertexColor, const uint8_t passType, float3 sampleCoord) const;
};

//MARK: Bump maps

// Metal 2 bump map - with bind points for the encoder
// The Metal 3 type is the structure defined on
// the C++ side, so only the Metal 2 version is
// declared here.
struct plMetal2Bumpmap
{
    char2 dTangentIndex [[ id(bumpMapDTangentIndexID) ]];
    texture2d<half> bumpTexture [[ id(bumpMapTextureID) ]];
    sampler bumpTextureSampler  [[ id(bumpMapSamplerID) ]];
    float scale [[ id(bumpMapDScaleID) ]];
};

// Tier 2 passes can be declared as an unbounded buffer.
// Tier 1 passes can't be passed as a single buffer so a
// bind point will have to be declared for each. Limit
// tier 1 to eight layers a pass.
struct plMetal2BumpMaps
{
#if SHADER_TIER == 2
    device plMetal2Bumpmap *bumps [[ buffer(BumpState) ]];

    constexpr device plMetal2Bumpmap& bumpAt( int index ) const
    {
        return bumps[index];
    };
#else
    // On tier 1 devices - support at most one bump map per
    // layer.

    device plMetal2Bumpmap* bump [[ buffer(BumpState) ]];

    constexpr device plMetal2Bumpmap& bumpAt( int index ) const
    {
        // The number of bump maps is compiled as a constant in
        // the shader. No one should ask for a higher bump.
        return *bump;
    };
#endif
};

// In Metal 3 - all we need to do for tier 2 is declare a buffer
// of `plMetalLayer` - the same type we share with C++.
#if __METAL_VERSION__ >= 300
struct plMetal3BumpMaps
{
    device plMetalBumpmap *bumps [[ buffer(BumpState) ]];

    constexpr device plMetalBumpmap& bumpAt( int index ) const
    {
        return bumps[index];
    };
};
#endif

#if __METAL_VERSION__ >= 300
typedef plMetal3BumpMaps ShaderBumpMapType;
#else
typedef plMetal2BumpMaps ShaderBumpMapType;
#endif
