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

////////////////////////////////////////////////////////////////////////////////
//  OpenGL Graphics Wrapper                                                   //
//  Provides an interface compatible with DX8Wrapper for cross-platform use   //
////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifdef __APPLE__
    #include <OpenGL/gl.h>
    #include <OpenGL/glu.h>
#else
    #include <GL/gl.h>
    #include <GL/glu.h>
#endif

#include <SDL2/SDL.h>
#include "always.h"
#include "matrix4.h"
#include "wwstring.h"
#include "vector4.h"

// Forward declarations
class VertexMaterialClass;
class CameraClass;
class LightEnvironmentClass;
class VertexBufferClass;
class IndexBufferClass;
class TextureClass;
class SurfaceClass;

// Constants matching DX8 wrapper
const unsigned MAX_TEXTURE_STAGES = 8;
const unsigned MAX_VERTEX_STREAMS = 2;

// Buffer types
enum {
    BUFFER_TYPE_GL,
    BUFFER_TYPE_SORTING,
    BUFFER_TYPE_DYNAMIC_GL,
    BUFFER_TYPE_DYNAMIC_SORTING,
    BUFFER_TYPE_INVALID
};

////////////////////////////////////////////////////////////////////////////////
//  OpenGL Graphics Wrapper Class                                             //
////////////////////////////////////////////////////////////////////////////////
class GLWrapper
{
public:
    // Initialization and shutdown
    static bool Init(SDL_Window* window, bool windowed);
    static void Shutdown();
    static bool Is_Inited() { return s_isInitialized; }
    
    // Device management
    static bool Reset_Device(bool windowed);
    static bool Begin_Scene();
    static bool End_Scene();
    static void Present();
    
    // State management
    static void Set_Viewport(int x, int y, int width, int height);
    static void Get_Viewport(int& x, int& y, int& width, int& height);
    
    // Clear operations
    static void Clear(bool clearColor, bool clearDepth, bool clearStencil,
                      float r, float g, float b, float a, float depth, int stencil);
    
    // Transform management
    static void Set_World_Matrix(const Matrix4& matrix);
    static void Set_View_Matrix(const Matrix4& matrix);
    static void Set_Projection_Matrix(const Matrix4& matrix);
    static const Matrix4& Get_World_Matrix() { return s_worldMatrix; }
    static const Matrix4& Get_View_Matrix() { return s_viewMatrix; }
    static const Matrix4& Get_Projection_Matrix() { return s_projMatrix; }
    
    // Render state management
    static void Set_Render_State(unsigned state, unsigned value);
    static unsigned Get_Render_State(unsigned state);
    
    // Texture stage state
    static void Set_Texture_Stage_State(unsigned stage, unsigned state, unsigned value);
    static unsigned Get_Texture_Stage_State(unsigned stage, unsigned state);
    
    // Texture binding
    static void Set_Texture(unsigned stage, TextureClass* texture);
    static TextureClass* Get_Texture(unsigned stage);
    
    // Vertex/Index buffer binding
    static void Set_Vertex_Buffer(VertexBufferClass* buffer);
    static void Set_Index_Buffer(IndexBufferClass* buffer);
    
    // Drawing
    static void Draw_Primitive(unsigned primitiveType, unsigned startVertex, unsigned primitiveCount);
    static void Draw_Indexed_Primitive(unsigned primitiveType, unsigned baseVertex, 
                                       unsigned numVertices, unsigned startIndex, unsigned primitiveCount);
    
    // Lighting
    static void Set_Ambient_Light(float r, float g, float b);
    static void Set_Light(int index, const void* lightData, bool enable);
    
    // Fog
    static void Set_Fog(bool enable, float start, float end, float r, float g, float b);
    
    // Alpha blending
    static void Set_Alpha_Test(bool enable, unsigned compareFunc, unsigned ref);
    static void Set_Alpha_Blend(bool enable, unsigned srcBlend, unsigned destBlend);
    
    // Depth testing
    static void Set_Depth_Test(bool enable, bool writeEnable, unsigned compareFunc);
    
    // Culling
    static void Set_Cull_Mode(unsigned mode);
    
    // Screen dimensions
    static int Get_Width() { return s_width; }
    static int Get_Height() { return s_height; }
    static bool Is_Windowed() { return s_windowed; }
    
    // Capability queries
    static bool Has_Stencil() { return s_hasStencil; }
    static int Get_Max_Texture_Size() { return s_maxTextureSize; }
    static int Get_Max_Texture_Stages() { return s_maxTextureStages; }
    
    // Screen capture
    static bool Capture_Screen(unsigned char* buffer, int width, int height);
    
    // Error handling
    static bool Check_GL_Error(const char* operation);

private:
    static bool s_isInitialized;
    static SDL_Window* s_window;
    static SDL_GLContext s_glContext;
    static bool s_windowed;
    static int s_width;
    static int s_height;
    static bool s_hasStencil;
    static int s_maxTextureSize;
    static int s_maxTextureStages;
    
    // Current state
    static Matrix4 s_worldMatrix;
    static Matrix4 s_viewMatrix;
    static Matrix4 s_projMatrix;
    static TextureClass* s_textures[MAX_TEXTURE_STAGES];
    static VertexBufferClass* s_vertexBuffer;
    static IndexBufferClass* s_indexBuffer;
};
