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
//  SDL-based game engine implementation for macOS and Linux                  //
////////////////////////////////////////////////////////////////////////////////

#include <SDL2/SDL.h>
#include "SDLDevice/Common/SDLGameEngine.h"
#include "SDLDevice/Common/SDLLocalFileSystem.h"
#include "SDLDevice/Common/SDLBIGFileSystem.h"
#include "SDLDevice/Common/SDLAudioManager.h"
#include "Common/PerfTimer.h"
#include "Common/GlobalData.h"
#include "GameNetwork/LANAPICallbacks.h"

// Message time (mimics TheMessageTime from Win32)
static Uint32 TheSDLMessageTime = 0;

//-------------------------------------------------------------------------------------------------
/** Constructor for SDLGameEngine */
//-------------------------------------------------------------------------------------------------
SDLGameEngine::SDLGameEngine()
    : m_sdlWindow(nullptr)
    , m_isMinimized(false)
{
}

//-------------------------------------------------------------------------------------------------
/** Destructor for SDLGameEngine */
//-------------------------------------------------------------------------------------------------
SDLGameEngine::~SDLGameEngine()
{
}

//-------------------------------------------------------------------------------------------------
/** Initialize the game engine */
//-------------------------------------------------------------------------------------------------
void SDLGameEngine::init(void)
{
    // Initialize SDL
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_TIMER | SDL_INIT_EVENTS) < 0) {
        fprintf(stderr, "SDL initialization failed: %s\n", SDL_GetError());
        return;
    }

    // Call parent init
    GameEngine::init();
}

//-------------------------------------------------------------------------------------------------
/** Reset the system */
//-------------------------------------------------------------------------------------------------
void SDLGameEngine::reset(void)
{
    GameEngine::reset();
}

//-------------------------------------------------------------------------------------------------
/** Update the game engine */
//-------------------------------------------------------------------------------------------------
void SDLGameEngine::update(void)
{
    // Call the engine normal update
    GameEngine::update();

    // Handle minimized state
    if (m_sdlWindow && m_isMinimized) {
        while (m_isMinimized && !TheGameEngine->getQuitting()) {
            // We are minimized. Sleep a bit & process events
            SDL_Delay(5);
            servicePlatformOS();

            if (TheLAN != nullptr) {
                TheLAN->setIsActive(isActive());
                TheLAN->update();
            }

            // If we are running a multiplayer game, keep running the logic
            if (TheGameLogic->isInInternetGame() || TheGameLogic->isInLanGame()) {
                break;
            }
        }

        // Restore audio when coming back from minimized
        if (TheAudio) {
            AudioAffect aa = (AudioAffect)0x10;
            TheAudio->setVolume(TheAudio->getVolume(aa), aa);
        }
    }

    // Process platform events
    servicePlatformOS();
}

//-------------------------------------------------------------------------------------------------
/** Process SDL events */
//-------------------------------------------------------------------------------------------------
void SDLGameEngine::servicePlatformOS(void)
{
    SDL_Event event;
    
    while (SDL_PollEvent(&event)) {
        TheSDLMessageTime = SDL_GetTicks();
        
        switch (event.type) {
            case SDL_QUIT:
                setQuitting(true);
                break;
                
            case SDL_WINDOWEVENT:
                switch (event.window.event) {
                    case SDL_WINDOWEVENT_MINIMIZED:
                        m_isMinimized = true;
                        setIsActive(false);
                        if (TheAudio) TheAudio->loseFocus();
                        break;
                        
                    case SDL_WINDOWEVENT_RESTORED:
                    case SDL_WINDOWEVENT_MAXIMIZED:
                        m_isMinimized = false;
                        setIsActive(true);
                        if (TheAudio) TheAudio->regainFocus();
                        break;
                        
                    case SDL_WINDOWEVENT_FOCUS_GAINED:
                        setIsActive(true);
                        if (TheKeyboard) TheKeyboard->resetKeys();
                        if (TheMouse) TheMouse->regainFocus();
                        if (TheAudio) TheAudio->regainFocus();
                        break;
                        
                    case SDL_WINDOWEVENT_FOCUS_LOST:
                        if (TheKeyboard) TheKeyboard->resetKeys();
                        if (TheMouse) TheMouse->loseFocus();
                        if (TheAudio) TheAudio->loseFocus();
                        break;
                }
                break;
                
            case SDL_KEYDOWN:
                if (event.key.keysym.sym == SDLK_ESCAPE) {
                    // Handle escape key
                    TheMessageStream->appendMessage(GameMessage::MSG_META_DEMO_INSTANT_QUIT);
                }
                // TODO: Forward to keyboard handler
                break;
                
            case SDL_KEYUP:
                // TODO: Forward to keyboard handler
                break;
                
            case SDL_MOUSEMOTION:
            case SDL_MOUSEBUTTONDOWN:
            case SDL_MOUSEBUTTONUP:
            case SDL_MOUSEWHEEL:
                // TODO: Forward to mouse handler
                break;
        }
        
        TheSDLMessageTime = 0;
    }
}

//-------------------------------------------------------------------------------------------------
/** Factory methods */
//-------------------------------------------------------------------------------------------------
LocalFileSystem* SDLGameEngine::createLocalFileSystem(void)
{
    return NEW SDLLocalFileSystem;
}

ArchiveFileSystem* SDLGameEngine::createArchiveFileSystem(void)
{
    return NEW SDLBIGFileSystem;
}

Radar* SDLGameEngine::createRadar(void)
{
    // TODO: Implement SDL-compatible radar
    return nullptr;
}

WebBrowser* SDLGameEngine::createWebBrowser(void)
{
    // Web browser not supported on SDL platforms
    return nullptr;
}

AudioManager* SDLGameEngine::createAudioManager(void)
{
    return NEW SDLAudioManager;
}
