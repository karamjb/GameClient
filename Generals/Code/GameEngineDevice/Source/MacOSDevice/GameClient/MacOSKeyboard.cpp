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

// TheSuperHackers @feature 2025 macOS port - SDL2-based keyboard implementation

#include "MacOSDevice/GameClient/MacOSKeyboard.h"
#include <cstring>

MacOSKeyboard::MacOSKeyboard()
{
    memset(m_keyStates, 0, sizeof(m_keyStates));
    memset(m_prevKeyStates, 0, sizeof(m_prevKeyStates));
}

MacOSKeyboard::~MacOSKeyboard()
{
}

void MacOSKeyboard::init()
{
    Keyboard::init();
}

void MacOSKeyboard::reset()
{
    memset(m_keyStates, 0, sizeof(m_keyStates));
    memset(m_prevKeyStates, 0, sizeof(m_prevKeyStates));
    Keyboard::reset();
}

void MacOSKeyboard::update()
{
    // Save previous frame's key states
    memcpy(m_prevKeyStates, m_keyStates, sizeof(m_keyStates));
    
    // Get current key states from SDL
    const Uint8* sdlKeyStates = SDL_GetKeyboardState(nullptr);
    memcpy(m_keyStates, sdlKeyStates, sizeof(m_keyStates));
    
    Keyboard::update();
}

Bool MacOSKeyboard::isKeyDown(KeyboardKey key) const
{
    SDL_Scancode scancode = mapKeyToScancode(key);
    if (scancode >= 0 && scancode < SDL_NUM_SCANCODES)
    {
        return m_keyStates[scancode] != 0;
    }
    return false;
}

Bool MacOSKeyboard::isKeyPressed(KeyboardKey key) const
{
    SDL_Scancode scancode = mapKeyToScancode(key);
    if (scancode >= 0 && scancode < SDL_NUM_SCANCODES)
    {
        return (m_keyStates[scancode] != 0) && (m_prevKeyStates[scancode] == 0);
    }
    return false;
}

Bool MacOSKeyboard::isKeyReleased(KeyboardKey key) const
{
    SDL_Scancode scancode = mapKeyToScancode(key);
    if (scancode >= 0 && scancode < SDL_NUM_SCANCODES)
    {
        return (m_keyStates[scancode] == 0) && (m_prevKeyStates[scancode] != 0);
    }
    return false;
}

void MacOSKeyboard::handleKeyEvent(const SDL_KeyboardEvent& event)
{
    // SDL already updates the keyboard state, so we just need to call update()
    // This function can be used for additional key event processing if needed
}

SDL_Scancode MacOSKeyboard::mapKeyToScancode(KeyboardKey key) const
{
    // TODO: Implement full key mapping based on KeyboardKey enum
    // For now, this is a basic stub
    return (SDL_Scancode)key;
}
