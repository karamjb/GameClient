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
//  Graphics API abstraction layer                                            //
//  This header provides a unified interface for both DirectX 8 and OpenGL    //
////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifdef RTS_PLATFORM_WINDOWS
    // Windows uses DirectX 8
    #include "dx8wrapper.h"
    
    // Alias the DX8 wrapper as the graphics wrapper
    typedef DX8Wrapper GfxWrapper;
    
#else
    // macOS/Linux uses OpenGL
    #include "OpenGL/glwrapper.h"
    
    // Alias the OpenGL wrapper as the graphics wrapper
    typedef GLWrapper GfxWrapper;
    
#endif
