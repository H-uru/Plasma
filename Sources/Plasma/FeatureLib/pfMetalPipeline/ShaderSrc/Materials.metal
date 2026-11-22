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

#include "MetalArgumentBuffers.h"
#include "MetalShaderCommon.h"

half4 FragmentShaderArguments::sampleLayer(const size_t index, const half4 vertexColor, const uint8_t passType, float3 sampleCoord) const
{
    if (passType == PassTypeColor) {
        return vertexColor;
    } else {
        if (miscFlags[index] & kMiscPerspProjection) {
            sampleCoord.xy /= sampleCoord.z;
        }

#if SHADER_TIER == 1
        // do the actual sample
        if (passType == PassTypeTexture) {
            return pass.buffer->textures[index].sample(pass.buffer->samplers[index], sampleCoord.xy);
        } else if (passType == PassTypeCubicTexture) {
            return pass.buffer->textures3D[index].sample(pass.buffer->samplers[index], sampleCoord.xyz);
        } else {
            return half4(0.h);
        }
#else
        device ShaderLayerType &layer = pass.layerAt(index);
        // do the actual sample
        if (passType == PassTypeTexture) {
            return layer.texture.sample(layer.sampler, sampleCoord.xy);
        } else if (passType == PassTypeCubicTexture) {
            return layer.texture3D.sample(layer.sampler, sampleCoord.xyz);
        } else {
            return half4(0.h);
        }
#endif
    }
}
