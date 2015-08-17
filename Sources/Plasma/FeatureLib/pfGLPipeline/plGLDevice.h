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
#ifndef _plGLDevice_h_
#define _plGLDevice_h_

#include "hsMatrix44.h"
#include "plGLDeviceRef.h"

#include <epoxy/gl.h>
#include <string_theory/string>

class plGLPipeline;
class plRenderTarget;

extern int plGLVersionOverride;
extern int plGLVersionReal;

inline int plGLVersion()
{
    // This exists for testing purposes to force the pipeline to behave as if a
    // specific version of OpenGL were present, mainly for ensuring
    // compatibility with older GL API versions on machines where newer
    // versions are available by default. To pretend to be limited to a
    // specific version, just return the GL version with the decimal removed as
    // an integer:
    return plGLVersionOverride != 0 ? plGLVersionOverride : plGLVersionReal;
}

class plGLDevice
{
    friend void InitEGLDevice(plGLDevice* dev);
    friend void InitWGLDevice(plGLDevice* dev);
    friend void InitCGLDevice(plGLDevice* dev);
    friend void InitGLXDevice(plGLDevice* dev);

    enum ContextType {
        kNone = 0,
        kWGL,
        kCGL,
        kGLX,
        kEGL
    };

public:
    typedef plGLVertexBufferRef VertexBufferRef;
    typedef plGLIndexBufferRef  IndexBufferRef;

protected:
    ST::string          fErrorMsg;
    plGLPipeline*       fPipeline;
    ContextType         fContextType;
    hsWindowHndl        fWindow;
    hsDisplayHndl       fDevice;
    void*               fDisplay;
    void*               fSurface;
    void*               fContext;
    size_t              fActiveThread;
    GLuint              fCurrentProgram;
    GLfloat             fMatrixL2W[16];
    GLfloat             fMatrixW2C[16];
    GLfloat             fMatrixProj[16];

public:
    plGLDevice();

    void Setup(plGLPipeline* pipe, hsWindowHndl window, hsDisplayHndl device);
    void Shutdown();

    /**
     * Initializes the OpenGL rendering context.
     */
    bool InitDevice();

    /**
     * Set rendering to the specified render target.
     *
     * Null rendertarget is the primary. Invalidates the state as required by
     * experience, not documentation.
     */
    void SetRenderTarget(plRenderTarget* target);

    /** Translate our viewport into a GL viewport. */
    void SetViewport();

    bool BeginRender();

    /**
     * Tell GL we're through rendering for this frame, and flip the back buffer
     * to front.
     */
    bool EndRender();

    /* Device Ref Functions **************************************************/
    void SetupVertexBufferRef(plGBufferGroup* owner, uint32_t idx, VertexBufferRef* vRef);
    void CheckStaticVertexBuffer(VertexBufferRef* vRef, plGBufferGroup* owner, uint32_t idx);
    void FillStaticVertexBufferRef(VertexBufferRef* ref, plGBufferGroup* group, uint32_t idx);
    void FillVolatileVertexBufferRef(VertexBufferRef* ref, plGBufferGroup* group, uint32_t idx);
    void SetupIndexBufferRef(plGBufferGroup* owner, uint32_t idx, IndexBufferRef* iRef);
    void CheckIndexBuffer(IndexBufferRef* iRef);
    void FillIndexBufferRef(IndexBufferRef* iRef, plGBufferGroup* owner, uint32_t idx);

    void SetProjectionMatrix(const hsMatrix44& src);
    void SetWorldToCameraMatrix(const hsMatrix44& src);
    void SetLocalToWorldMatrix(const hsMatrix44& src);

    struct TextureRef;

    ST::string GetErrorString() const { return fErrorMsg; }
    bool HasContext() const { return fContextType != kNone; }

    const hsDisplayHndl GetDisplayDevice() const { return fDevice; }
    const GLfloat* GetL2WMatrix() const { return fMatrixL2W; }
    const GLfloat* GetW2CMatrix() const { return fMatrixW2C; }
    const GLfloat* GetProjectionMatrix() const { return fMatrixProj; }

    const GLuint GetCurrentProgram() const { return fCurrentProgram; }
    void SetCurrentProgram(GLuint program) { fCurrentProgram = program; }
};

#endif

