/*
**	Command & Conquer Generals Zero Hour(tm)
**	Copyright 2025 TheSuperHackers
**
**	This program is free software: you can redistribute it and/or modify
**	it under the terms of the GNU General Public License as published by
**	the Free Software Foundation, either version 3 of the License, or
**	(at your option) any later version.
**
**	This program is distributed in the hope that it will be useful,
**	but WITHOUT ANY WARRANTY; without even the implied warranty of
**	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
**	GNU General Public License for more details.
**
**	You should have received a copy of the GNU General Public License
**	along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

// TheSuperHackers @feature 2025 macOS port - Graphics API abstraction layer

#pragma once

/**
 * Platform-independent graphics API abstraction.
 * 
 * This header provides a common interface for different graphics backends:
 * - DirectX 8 (Windows)
 * - OpenGL (macOS, Linux)
 * - Metal (macOS, future)
 * 
 * The actual implementation is selected at compile time based on the platform.
 */

#if defined(_WIN32) && !defined(PLATFORM_MACOS) && !defined(PLATFORM_LINUX)
    // Use DirectX 8 on Windows
    #define RENDER_API_DX8
    #include <d3d8.h>
    #include <d3dx8.h>
    
    // Type aliases for DirectX
    typedef IDirect3D8              RenderAPIInterface;
    typedef IDirect3DDevice8        RenderAPIDevice;
    typedef IDirect3DTexture8       RenderAPITexture;
    typedef IDirect3DVertexBuffer8  RenderAPIVertexBuffer;
    typedef IDirect3DIndexBuffer8   RenderAPIIndexBuffer;
    typedef D3DFORMAT               RenderAPIFormat;
    typedef D3DPRIMITIVETYPE        RenderAPIPrimitiveType;
    
#elif defined(PLATFORM_MACOS) || defined(__APPLE__)
    // Use OpenGL on macOS
    #define RENDER_API_OPENGL
    
    #ifdef __APPLE__
        #include <OpenGL/gl3.h>
        #include <OpenGL/gl3ext.h>
    #else
        #include <GL/glew.h>
        #include <GL/gl.h>
    #endif
    
    // Forward declarations for OpenGL wrapper classes
    // These will wrap OpenGL state and objects to match DirectX API
    class RenderAPIInterface;
    class RenderAPIDevice;
    class RenderAPITexture;
    class RenderAPIVertexBuffer;
    class RenderAPIIndexBuffer;
    
    typedef GLenum RenderAPIFormat;
    typedef GLenum RenderAPIPrimitiveType;
    
#else
    // Linux and other platforms - use OpenGL
    #define RENDER_API_OPENGL
    #include <GL/glew.h>
    #include <GL/gl.h>
    
    class RenderAPIInterface;
    class RenderAPIDevice;
    class RenderAPITexture;
    class RenderAPIVertexBuffer;
    class RenderAPIIndexBuffer;
    
    typedef GLenum RenderAPIFormat;
    typedef GLenum RenderAPIPrimitiveType;
    
#endif

/**
 * Common format definitions that map to platform-specific formats
 */
namespace RenderFormat
{
    #ifdef RENDER_API_DX8
        const RenderAPIFormat UNKNOWN = D3DFMT_UNKNOWN;
        const RenderAPIFormat R8G8B8 = D3DFMT_R8G8B8;
        const RenderAPIFormat A8R8G8B8 = D3DFMT_A8R8G8B8;
        const RenderAPIFormat X8R8G8B8 = D3DFMT_X8R8G8B8;
        const RenderAPIFormat R5G6B5 = D3DFMT_R5G6B5;
        const RenderAPIFormat DXT1 = D3DFMT_DXT1;
        const RenderAPIFormat DXT3 = D3DFMT_DXT3;
        const RenderAPIFormat DXT5 = D3DFMT_DXT5;
    #else
        // OpenGL format placeholders - these will need proper mapping
        const RenderAPIFormat UNKNOWN = 0;
        const RenderAPIFormat R8G8B8 = GL_RGB8;
        const RenderAPIFormat A8R8G8B8 = GL_RGBA8;
        const RenderAPIFormat X8R8G8B8 = GL_RGB8;
        const RenderAPIFormat R5G6B5 = GL_RGB565;
        const RenderAPIFormat DXT1 = GL_COMPRESSED_RGBA_S3TC_DXT1_EXT;
        const RenderAPIFormat DXT3 = GL_COMPRESSED_RGBA_S3TC_DXT3_EXT;
        const RenderAPIFormat DXT5 = GL_COMPRESSED_RGBA_S3TC_DXT5_EXT;
    #endif
}

/**
 * Common primitive type definitions
 */
namespace RenderPrimitive
{
    #ifdef RENDER_API_DX8
        const RenderAPIPrimitiveType POINTLIST = D3DPT_POINTLIST;
        const RenderAPIPrimitiveType LINELIST = D3DPT_LINELIST;
        const RenderAPIPrimitiveType LINESTRIP = D3DPT_LINESTRIP;
        const RenderAPIPrimitiveType TRIANGLELIST = D3DPT_TRIANGLELIST;
        const RenderAPIPrimitiveType TRIANGLESTRIP = D3DPT_TRIANGLESTRIP;
        const RenderAPIPrimitiveType TRIANGLEFAN = D3DPT_TRIANGLEFAN;
    #else
        const RenderAPIPrimitiveType POINTLIST = GL_POINTS;
        const RenderAPIPrimitiveType LINELIST = GL_LINES;
        const RenderAPIPrimitiveType LINESTRIP = GL_LINE_STRIP;
        const RenderAPIPrimitiveType TRIANGLELIST = GL_TRIANGLES;
        const RenderAPIPrimitiveType TRIANGLESTRIP = GL_TRIANGLE_STRIP;
        const RenderAPIPrimitiveType TRIANGLEFAN = GL_TRIANGLE_FAN;
    #endif
}

// Include platform-specific implementations
#ifdef RENDER_API_OPENGL
    // OpenGL wrapper implementations will go here
    // TODO: Implement OpenGL wrapper classes
#endif
