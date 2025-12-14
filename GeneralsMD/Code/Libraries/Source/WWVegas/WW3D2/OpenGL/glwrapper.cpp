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
//  OpenGL Graphics Wrapper Implementation                                    //
////////////////////////////////////////////////////////////////////////////////

#include "glwrapper.h"
#include <cstdio>

// Static member initialization
bool GLWrapper::s_isInitialized = false;
SDL_Window* GLWrapper::s_window = nullptr;
SDL_GLContext GLWrapper::s_glContext = nullptr;
bool GLWrapper::s_windowed = true;
int GLWrapper::s_width = 800;
int GLWrapper::s_height = 600;
bool GLWrapper::s_hasStencil = false;
int GLWrapper::s_maxTextureSize = 2048;
int GLWrapper::s_maxTextureStages = 4;

Matrix4 GLWrapper::s_worldMatrix;
Matrix4 GLWrapper::s_viewMatrix;
Matrix4 GLWrapper::s_projMatrix;
TextureClass* GLWrapper::s_textures[MAX_TEXTURE_STAGES] = {nullptr};
VertexBufferClass* GLWrapper::s_vertexBuffer = nullptr;
IndexBufferClass* GLWrapper::s_indexBuffer = nullptr;

//-------------------------------------------------------------------------------------------------
bool GLWrapper::Init(SDL_Window* window, bool windowed)
{
    if (s_isInitialized) {
        return true;
    }
    
    s_window = window;
    s_windowed = windowed;
    
    // Get window size
    SDL_GetWindowSize(window, &s_width, &s_height);
    
    // Set OpenGL attributes
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 2);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 1);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);
    SDL_GL_SetAttribute(SDL_GL_STENCIL_SIZE, 8);
    
    // Create OpenGL context
    s_glContext = SDL_GL_CreateContext(window);
    if (!s_glContext) {
        fprintf(stderr, "GLWrapper: Failed to create OpenGL context: %s\n", SDL_GetError());
        return false;
    }
    
    // Enable VSync
    SDL_GL_SetSwapInterval(1);
    
    // Query capabilities
    glGetIntegerv(GL_MAX_TEXTURE_SIZE, &s_maxTextureSize);
    
    // Check for stencil buffer
    int stencilBits = 0;
    SDL_GL_GetAttribute(SDL_GL_STENCIL_SIZE, &stencilBits);
    s_hasStencil = stencilBits > 0;
    
    // Initialize OpenGL state
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);
    glClearDepth(1.0f);
    
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glFrontFace(GL_CW);  // C&C uses clockwise winding
    
    glShadeModel(GL_SMOOTH);
    glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);
    
    // Initialize matrices to identity
    s_worldMatrix.Make_Identity();
    s_viewMatrix.Make_Identity();
    s_projMatrix.Make_Identity();
    
    // Set viewport
    glViewport(0, 0, s_width, s_height);
    
    s_isInitialized = true;
    
    printf("GLWrapper: Initialized OpenGL %s\n", glGetString(GL_VERSION));
    printf("GLWrapper: Renderer: %s\n", glGetString(GL_RENDERER));
    printf("GLWrapper: Max texture size: %d\n", s_maxTextureSize);
    
    return true;
}

//-------------------------------------------------------------------------------------------------
void GLWrapper::Shutdown()
{
    if (!s_isInitialized) {
        return;
    }
    
    // Clear texture references
    for (int i = 0; i < MAX_TEXTURE_STAGES; i++) {
        s_textures[i] = nullptr;
    }
    
    s_vertexBuffer = nullptr;
    s_indexBuffer = nullptr;
    
    if (s_glContext) {
        SDL_GL_DeleteContext(s_glContext);
        s_glContext = nullptr;
    }
    
    s_window = nullptr;
    s_isInitialized = false;
}

//-------------------------------------------------------------------------------------------------
bool GLWrapper::Reset_Device(bool windowed)
{
    s_windowed = windowed;
    
    if (s_window) {
        SDL_GetWindowSize(s_window, &s_width, &s_height);
        glViewport(0, 0, s_width, s_height);
    }
    
    return true;
}

//-------------------------------------------------------------------------------------------------
bool GLWrapper::Begin_Scene()
{
    return s_isInitialized;
}

//-------------------------------------------------------------------------------------------------
bool GLWrapper::End_Scene()
{
    return s_isInitialized;
}

//-------------------------------------------------------------------------------------------------
void GLWrapper::Present()
{
    if (s_window) {
        SDL_GL_SwapWindow(s_window);
    }
}

//-------------------------------------------------------------------------------------------------
void GLWrapper::Set_Viewport(int x, int y, int width, int height)
{
    glViewport(x, y, width, height);
}

//-------------------------------------------------------------------------------------------------
void GLWrapper::Get_Viewport(int& x, int& y, int& width, int& height)
{
    GLint viewport[4];
    glGetIntegerv(GL_VIEWPORT, viewport);
    x = viewport[0];
    y = viewport[1];
    width = viewport[2];
    height = viewport[3];
}

//-------------------------------------------------------------------------------------------------
void GLWrapper::Clear(bool clearColor, bool clearDepth, bool clearStencil,
                      float r, float g, float b, float a, float depth, int stencil)
{
    GLbitfield mask = 0;
    
    if (clearColor) {
        glClearColor(r, g, b, a);
        mask |= GL_COLOR_BUFFER_BIT;
    }
    
    if (clearDepth) {
        glClearDepth(depth);
        mask |= GL_DEPTH_BUFFER_BIT;
    }
    
    if (clearStencil && s_hasStencil) {
        glClearStencil(stencil);
        mask |= GL_STENCIL_BUFFER_BIT;
    }
    
    if (mask) {
        glClear(mask);
    }
}

//-------------------------------------------------------------------------------------------------
void GLWrapper::Set_World_Matrix(const Matrix4& matrix)
{
    s_worldMatrix = matrix;
    
    // In OpenGL, we combine world and view matrices into the modelview matrix
    Matrix4 modelView = s_viewMatrix * s_worldMatrix;
    
    glMatrixMode(GL_MODELVIEW);
    glLoadMatrixf((const float*)&modelView);
}

//-------------------------------------------------------------------------------------------------
void GLWrapper::Set_View_Matrix(const Matrix4& matrix)
{
    s_viewMatrix = matrix;
    
    // Update the modelview matrix
    Matrix4 modelView = s_viewMatrix * s_worldMatrix;
    
    glMatrixMode(GL_MODELVIEW);
    glLoadMatrixf((const float*)&modelView);
}

//-------------------------------------------------------------------------------------------------
void GLWrapper::Set_Projection_Matrix(const Matrix4& matrix)
{
    s_projMatrix = matrix;
    
    glMatrixMode(GL_PROJECTION);
    glLoadMatrixf((const float*)&matrix);
    glMatrixMode(GL_MODELVIEW);
}

//-------------------------------------------------------------------------------------------------
void GLWrapper::Set_Render_State(unsigned state, unsigned value)
{
    // TODO: Map DirectX render states to OpenGL state changes
    // This is a stub implementation
}

//-------------------------------------------------------------------------------------------------
unsigned GLWrapper::Get_Render_State(unsigned state)
{
    // TODO: Query OpenGL state
    return 0;
}

//-------------------------------------------------------------------------------------------------
void GLWrapper::Set_Texture_Stage_State(unsigned stage, unsigned state, unsigned value)
{
    // TODO: Map DirectX texture stage states to OpenGL texture environment
}

//-------------------------------------------------------------------------------------------------
unsigned GLWrapper::Get_Texture_Stage_State(unsigned stage, unsigned state)
{
    return 0;
}

//-------------------------------------------------------------------------------------------------
void GLWrapper::Set_Texture(unsigned stage, TextureClass* texture)
{
    if (stage >= MAX_TEXTURE_STAGES) {
        return;
    }
    
    s_textures[stage] = texture;
    
    glActiveTexture(GL_TEXTURE0 + stage);
    
    if (texture) {
        // TODO: Bind the actual OpenGL texture
        // glBindTexture(GL_TEXTURE_2D, texture->GetGLHandle());
    } else {
        glBindTexture(GL_TEXTURE_2D, 0);
    }
}

//-------------------------------------------------------------------------------------------------
TextureClass* GLWrapper::Get_Texture(unsigned stage)
{
    if (stage >= MAX_TEXTURE_STAGES) {
        return nullptr;
    }
    return s_textures[stage];
}

//-------------------------------------------------------------------------------------------------
void GLWrapper::Set_Vertex_Buffer(VertexBufferClass* buffer)
{
    s_vertexBuffer = buffer;
    // TODO: Bind vertex buffer/VAO
}

//-------------------------------------------------------------------------------------------------
void GLWrapper::Set_Index_Buffer(IndexBufferClass* buffer)
{
    s_indexBuffer = buffer;
    // TODO: Bind index buffer
}

//-------------------------------------------------------------------------------------------------
void GLWrapper::Draw_Primitive(unsigned primitiveType, unsigned startVertex, unsigned primitiveCount)
{
    // TODO: Implement primitive drawing
    // Map DirectX primitive types to OpenGL
}

//-------------------------------------------------------------------------------------------------
void GLWrapper::Draw_Indexed_Primitive(unsigned primitiveType, unsigned baseVertex,
                                       unsigned numVertices, unsigned startIndex, unsigned primitiveCount)
{
    // TODO: Implement indexed primitive drawing
}

//-------------------------------------------------------------------------------------------------
void GLWrapper::Set_Ambient_Light(float r, float g, float b)
{
    GLfloat ambient[] = { r, g, b, 1.0f };
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, ambient);
}

//-------------------------------------------------------------------------------------------------
void GLWrapper::Set_Light(int index, const void* lightData, bool enable)
{
    GLenum light = GL_LIGHT0 + index;
    
    if (enable) {
        glEnable(light);
        // TODO: Set light properties from lightData
    } else {
        glDisable(light);
    }
}

//-------------------------------------------------------------------------------------------------
void GLWrapper::Set_Fog(bool enable, float start, float end, float r, float g, float b)
{
    if (enable) {
        glEnable(GL_FOG);
        glFogi(GL_FOG_MODE, GL_LINEAR);
        glFogf(GL_FOG_START, start);
        glFogf(GL_FOG_END, end);
        GLfloat fogColor[] = { r, g, b, 1.0f };
        glFogfv(GL_FOG_COLOR, fogColor);
    } else {
        glDisable(GL_FOG);
    }
}

//-------------------------------------------------------------------------------------------------
void GLWrapper::Set_Alpha_Test(bool enable, unsigned compareFunc, unsigned ref)
{
    if (enable) {
        glEnable(GL_ALPHA_TEST);
        // TODO: Map DirectX compare functions to OpenGL
        glAlphaFunc(GL_GEQUAL, ref / 255.0f);
    } else {
        glDisable(GL_ALPHA_TEST);
    }
}

//-------------------------------------------------------------------------------------------------
void GLWrapper::Set_Alpha_Blend(bool enable, unsigned srcBlend, unsigned destBlend)
{
    if (enable) {
        glEnable(GL_BLEND);
        // TODO: Map DirectX blend factors to OpenGL
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    } else {
        glDisable(GL_BLEND);
    }
}

//-------------------------------------------------------------------------------------------------
void GLWrapper::Set_Depth_Test(bool enable, bool writeEnable, unsigned compareFunc)
{
    if (enable) {
        glEnable(GL_DEPTH_TEST);
    } else {
        glDisable(GL_DEPTH_TEST);
    }
    
    glDepthMask(writeEnable ? GL_TRUE : GL_FALSE);
    
    // TODO: Map DirectX compare functions to OpenGL
    glDepthFunc(GL_LEQUAL);
}

//-------------------------------------------------------------------------------------------------
void GLWrapper::Set_Cull_Mode(unsigned mode)
{
    // TODO: Map DirectX cull modes to OpenGL
    switch (mode) {
        case 1: // D3DCULL_NONE
            glDisable(GL_CULL_FACE);
            break;
        case 2: // D3DCULL_CW
            glEnable(GL_CULL_FACE);
            glCullFace(GL_BACK);
            glFrontFace(GL_CW);
            break;
        case 3: // D3DCULL_CCW
            glEnable(GL_CULL_FACE);
            glCullFace(GL_BACK);
            glFrontFace(GL_CCW);
            break;
    }
}

//-------------------------------------------------------------------------------------------------
bool GLWrapper::Capture_Screen(unsigned char* buffer, int width, int height)
{
    if (!buffer) {
        return false;
    }
    
    glReadPixels(0, 0, width, height, GL_RGBA, GL_UNSIGNED_BYTE, buffer);
    
    // Flip vertically (OpenGL has origin at bottom-left)
    int rowSize = width * 4;
    unsigned char* tempRow = new unsigned char[rowSize];
    for (int y = 0; y < height / 2; y++) {
        unsigned char* top = buffer + y * rowSize;
        unsigned char* bottom = buffer + (height - 1 - y) * rowSize;
        memcpy(tempRow, top, rowSize);
        memcpy(top, bottom, rowSize);
        memcpy(bottom, tempRow, rowSize);
    }
    delete[] tempRow;
    
    return true;
}

//-------------------------------------------------------------------------------------------------
bool GLWrapper::Check_GL_Error(const char* operation)
{
    GLenum error = glGetError();
    if (error != GL_NO_ERROR) {
        const char* errorStr = "Unknown error";
        switch (error) {
            case GL_INVALID_ENUM: errorStr = "GL_INVALID_ENUM"; break;
            case GL_INVALID_VALUE: errorStr = "GL_INVALID_VALUE"; break;
            case GL_INVALID_OPERATION: errorStr = "GL_INVALID_OPERATION"; break;
            case GL_OUT_OF_MEMORY: errorStr = "GL_OUT_OF_MEMORY"; break;
        }
        fprintf(stderr, "OpenGL error in %s: %s\n", operation, errorStr);
        return true;
    }
    return false;
}
