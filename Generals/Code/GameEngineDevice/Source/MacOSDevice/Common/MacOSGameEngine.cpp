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

// TheSuperHackers @feature 2025 macOS port - GameEngine implementation for macOS

#include "MacOSDevice/Common/MacOSGameEngine.h"
#include "Common/Debug.h"
#include <SDL2/SDL.h>

MacOSGameEngine::MacOSGameEngine()
{
}

MacOSGameEngine::~MacOSGameEngine()
{
}

void MacOSGameEngine::init( void )
{
    // Initialize SDL2
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_EVENTS | SDL_INIT_JOYSTICK) < 0)
    {
        DEBUG_LOG("Failed to initialize SDL2: %s\n", SDL_GetError());
        return;
    }

    // Call base class init
    GameEngine::init();
}

void MacOSGameEngine::reset( void )
{
    GameEngine::reset();
}

void MacOSGameEngine::update( void )
{
    // Process SDL events
    SDL_Event event;
    while (SDL_PollEvent(&event))
    {
        if (event.type == SDL_QUIT)
        {
            // Handle quit event
            // TODO: Trigger game shutdown
        }
        // TODO: Handle other events (keyboard, mouse, etc.)
    }

    // Call base class update
    GameEngine::update();
}

void MacOSGameEngine::serviceWindowsOS( void )
{
    // On macOS, SDL handles event processing
    // This function is kept for compatibility but does minimal work
    SDL_PumpEvents();
}
