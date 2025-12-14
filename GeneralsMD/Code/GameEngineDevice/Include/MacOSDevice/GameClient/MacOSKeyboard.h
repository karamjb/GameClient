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

// TheSuperHackers @feature 2025 macOS port - SDL2-based keyboard handler

#pragma once

#include "GameClient/Keyboard.h"
#include <SDL2/SDL.h>

/**
 * macOS keyboard implementation using SDL2.
 */
class MacOSKeyboard : public Keyboard
{
public:
    MacOSKeyboard();
    virtual ~MacOSKeyboard();

    virtual void init() override;
    virtual void reset() override;
    virtual void update() override;
    
    virtual Bool isKeyDown(KeyboardKey key) const override;
    virtual Bool isKeyPressed(KeyboardKey key) const override;
    virtual Bool isKeyReleased(KeyboardKey key) const override;
    
    void handleKeyEvent(const SDL_KeyboardEvent& event);

protected:
    Uint8 m_keyStates[SDL_NUM_SCANCODES];
    Uint8 m_prevKeyStates[SDL_NUM_SCANCODES];
    
    SDL_Scancode mapKeyToScancode(KeyboardKey key) const;
};
