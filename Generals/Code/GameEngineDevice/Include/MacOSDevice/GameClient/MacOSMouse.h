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

// TheSuperHackers @feature 2025 macOS port - SDL2-based mouse handler

#pragma once

#include "GameClient/Mouse.h"
#include <SDL2/SDL.h>

/**
 * macOS mouse implementation using SDL2.
 */
class MacOSMouse : public Mouse
{
public:
    MacOSMouse();
    virtual ~MacOSMouse();

    virtual void init() override;
    virtual void reset() override;
    virtual void update() override;
    
    virtual void getPosition(Int32 *x, Int32 *y) const override;
    virtual void setPosition(Int32 x, Int32 y) override;
    
    virtual Bool isButtonDown(MouseButton button) const override;
    virtual Bool isButtonPressed(MouseButton button) const override;
    virtual Bool isButtonReleased(MouseButton button) const override;
    
    virtual Int32 getWheelDelta() const override;
    
    void handleMouseEvent(const SDL_MouseButtonEvent& event);
    void handleMouseMotionEvent(const SDL_MouseMotionEvent& event);
    void handleMouseWheelEvent(const SDL_MouseWheelEvent& event);

protected:
    Int32 m_x;
    Int32 m_y;
    Int32 m_wheelDelta;
    Uint32 m_buttonStates;
    Uint32 m_prevButtonStates;
};
