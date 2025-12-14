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

// TheSuperHackers @feature 2025 macOS port - SDL2-based mouse implementation

#include "MacOSDevice/GameClient/MacOSMouse.h"

MacOSMouse::MacOSMouse()
    : m_x(0)
    , m_y(0)
    , m_wheelDelta(0)
    , m_buttonStates(0)
    , m_prevButtonStates(0)
{
}

MacOSMouse::~MacOSMouse()
{
}

void MacOSMouse::init()
{
    Mouse::init();
}

void MacOSMouse::reset()
{
    m_x = 0;
    m_y = 0;
    m_wheelDelta = 0;
    m_buttonStates = 0;
    m_prevButtonStates = 0;
    Mouse::reset();
}

void MacOSMouse::update()
{
    // Save previous button states
    m_prevButtonStates = m_buttonStates;
    
    // Get current mouse state
    m_buttonStates = SDL_GetMouseState(&m_x, &m_y);
    
    // Reset wheel delta (will be updated by wheel events)
    m_wheelDelta = 0;
    
    Mouse::update();
}

void MacOSMouse::getPosition(Int32 *x, Int32 *y) const
{
    if (x) *x = m_x;
    if (y) *y = m_y;
}

void MacOSMouse::setPosition(Int32 x, Int32 y)
{
    SDL_WarpMouseGlobal(x, y);
    m_x = x;
    m_y = y;
}

Bool MacOSMouse::isButtonDown(MouseButton button) const
{
    Uint32 sdlButton = 0;
    switch (button)
    {
        case MOUSE_LEFT:   sdlButton = SDL_BUTTON_LMASK; break;
        case MOUSE_RIGHT:  sdlButton = SDL_BUTTON_RMASK; break;
        case MOUSE_MIDDLE: sdlButton = SDL_BUTTON_MMASK; break;
        default: return false;
    }
    return (m_buttonStates & sdlButton) != 0;
}

Bool MacOSMouse::isButtonPressed(MouseButton button) const
{
    Uint32 sdlButton = 0;
    switch (button)
    {
        case MOUSE_LEFT:   sdlButton = SDL_BUTTON_LMASK; break;
        case MOUSE_RIGHT:  sdlButton = SDL_BUTTON_RMASK; break;
        case MOUSE_MIDDLE: sdlButton = SDL_BUTTON_MMASK; break;
        default: return false;
    }
    return ((m_buttonStates & sdlButton) != 0) && ((m_prevButtonStates & sdlButton) == 0);
}

Bool MacOSMouse::isButtonReleased(MouseButton button) const
{
    Uint32 sdlButton = 0;
    switch (button)
    {
        case MOUSE_LEFT:   sdlButton = SDL_BUTTON_LMASK; break;
        case MOUSE_RIGHT:  sdlButton = SDL_BUTTON_RMASK; break;
        case MOUSE_MIDDLE: sdlButton = SDL_BUTTON_MMASK; break;
        default: return false;
    }
    return ((m_buttonStates & sdlButton) == 0) && ((m_prevButtonStates & sdlButton) != 0);
}

Int32 MacOSMouse::getWheelDelta() const
{
    return m_wheelDelta;
}

void MacOSMouse::handleMouseEvent(const SDL_MouseButtonEvent& event)
{
    // SDL automatically updates button states via SDL_GetMouseState
    // This function can be used for additional mouse button processing if needed
}

void MacOSMouse::handleMouseMotionEvent(const SDL_MouseMotionEvent& event)
{
    m_x = event.x;
    m_y = event.y;
}

void MacOSMouse::handleMouseWheelEvent(const SDL_MouseWheelEvent& event)
{
    m_wheelDelta = event.y;
}
