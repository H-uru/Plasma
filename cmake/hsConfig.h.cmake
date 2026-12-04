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

#ifndef HeadSpinConfigHDefined
#define HeadSpinConfigHDefined

/* Compiler settings */
#cmakedefine HAVE_BUILTIN_AVAILABLE
#cmakedefine HAVE_CPUID
#cmakedefine HAVE_AVX2
#cmakedefine HAVE_AVX
#cmakedefine HAVE_SSE42
#cmakedefine HAVE_SSSE3
#cmakedefine HAVE_SSE41
#cmakedefine HAVE_SSE4
#cmakedefine HAVE_SSE3
#cmakedefine HAVE_SSE2
#cmakedefine HAVE_SSE1
#cmakedefine HAVE_NEON

/* External library usage */
#cmakedefine USE_EGL
#cmakedefine USE_SPEEX
#cmakedefine USE_OPUS
#cmakedefine USE_VIDEOTOOLBOX
#cmakedefine USE_VPX
#cmakedefine USE_WEBM
#cmakedefine USE_WAYLAND
#cmakedefine USE_X11
#cmakedefine USE_XAW
#cmakedefine USE_XFIXES
#cmakedefine USE_XPM
#cmakedefine USE_XRANDR

#cmakedefine HAVE_SYSCTL
#cmakedefine HAVE_SYSDIR
#cmakedefine HAVE_SYSINFO
#cmakedefine HAVE_SHELLSCALINGAPI
#cmakedefine HAVE_PTHREAD_SETNAME_NP
#cmakedefine HAVE_STRNLEN

/* User settings */
#cmakedefine USE_PLATFORM_MANIFESTS

#endif
