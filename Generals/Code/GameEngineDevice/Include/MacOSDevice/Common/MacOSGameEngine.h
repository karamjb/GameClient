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

#pragma once

#include "Common/GameEngine.h"
#include "GameLogic/GameLogic.h"
#include "GameNetwork/NetworkInterface.h"
#include "MacOSDevice/Audio/OpenALAudioManager.h"
#include "StdDevice/Common/StdBIGFileSystem.h"
#include "StdDevice/Common/StdLocalFileSystem.h"
#include "W3DDevice/Common/W3DModuleFactory.h"
#include "W3DDevice/GameLogic/W3DGameLogic.h"
#include "W3DDevice/GameClient/W3DGameClient.h"
#include "W3DDevice/Common/W3DFunctionLexicon.h"
#include "W3DDevice/Common/W3DRadar.h"
#include "W3DDevice/Common/W3DThingFactory.h"

/**
 * macOS implementation of the GameEngine.
 * Uses SDL2 for window management and OpenAL for audio.
 */
class MacOSGameEngine : public GameEngine
{
public:
    MacOSGameEngine();
    virtual ~MacOSGameEngine();

    virtual void init( void );
    virtual void reset( void );
    virtual void update( void );
    virtual void serviceWindowsOS( void );  // Renamed but kept for compatibility

protected:
    virtual GameLogic *createGameLogic( void );
    virtual GameClient *createGameClient( void );
    virtual ModuleFactory *createModuleFactory( void );
    virtual ThingFactory *createThingFactory( void );
    virtual FunctionLexicon *createFunctionLexicon( void );
    virtual LocalFileSystem *createLocalFileSystem( void );
    virtual ArchiveFileSystem *createArchiveFileSystem( void );
    virtual NetworkInterface *createNetwork( void );
    virtual Radar *createRadar( void );
    virtual WebBrowser *createWebBrowser( void );
    virtual AudioManager *createAudioManager( void );
    virtual ParticleSystemManager* createParticleSystemManager( void );
};

// INLINE
inline GameLogic *MacOSGameEngine::createGameLogic( void ) { return NEW W3DGameLogic; }
inline GameClient *MacOSGameEngine::createGameClient( void ) { return NEW W3DGameClient; }
inline ModuleFactory *MacOSGameEngine::createModuleFactory( void ) { return NEW W3DModuleFactory; }
inline ThingFactory *MacOSGameEngine::createThingFactory( void ) { return NEW W3DThingFactory; }
inline FunctionLexicon *MacOSGameEngine::createFunctionLexicon( void ) { return NEW W3DFunctionLexicon; }
inline LocalFileSystem *MacOSGameEngine::createLocalFileSystem( void ) { return NEW StdLocalFileSystem; }
inline ArchiveFileSystem *MacOSGameEngine::createArchiveFileSystem( void ) { return NEW StdBIGFileSystem; }
inline ParticleSystemManager* MacOSGameEngine::createParticleSystemManager( void ) { return NEW W3DParticleSystemManager; }

inline NetworkInterface *MacOSGameEngine::createNetwork( void ) { return NetworkInterface::createNetwork(); }
inline Radar *MacOSGameEngine::createRadar( void ) { return NEW W3DRadar; }
inline WebBrowser *MacOSGameEngine::createWebBrowser( void ) { return nullptr; } // Web browser not supported on macOS yet
inline AudioManager *MacOSGameEngine::createAudioManager( void ) { return NEW OpenALAudioManager; }
