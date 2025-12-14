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

// TheSuperHackers @feature 2025 macOS port - macOS entry point

#ifdef __APPLE__

#include <SDL2/SDL.h>
#include <stdlib.h>

#include "Lib/BaseType.h"
#include "Common/CommandLine.h"
#include "Common/CriticalSection.h"
#include "Common/GlobalData.h"
#include "Common/GameEngine.h"
#include "Common/Debug.h"
#include "Common/GameMemory.h"
#include "Common/MessageStream.h"
#include "Common/Team.h"
#include "GameClient/ClientInstance.h"
#include "MacOSDevice/Common/MacOSGameEngine.h"
#include "Common/version.h"
#include "BuildVersion.h"
#include "GeneratedVersion.h"

// Global variables
const Char* g_strFile = "data/Generals.str";
const Char* g_csfFile = "data/%s/Generals.csf";
const char* gAppPrefix = "";

// Forward declarations
int GameMain();
GameEngine* CreateGameEngine(void);

// CreateGameEngine
GameEngine* CreateGameEngine(void)
{
    MacOSGameEngine* engine = NEW MacOSGameEngine;
    engine->setIsActive(true);
    return engine;
}

// Main entry point for macOS
int main(int argc, char* argv[])
{
    int exitcode = 0;

    try
    {
        // Initialize memory manager
        CommandLine::setupCommandLine(argc, argv);
        
        // Parse command line
        CommandLine::parseCommandLineForStartup();
        
        // Set up version info
        TheVersion = NEW Version;
        TheVersion->setVersion(VERSION_MAJOR, VERSION_MINOR, VERSION_BUILDNUM, VERSION_LOCALBUILDNUM,
            AsciiString(VERSION_BUILDUSER), AsciiString(VERSION_BUILDLOC),
            AsciiString(__TIME__), AsciiString(__DATE__));
        
        // Initialize client instance (prevent multiple instances)
        if (!rts::ClientInstance::initialize())
        {
            DEBUG_LOG(("Generals is already running... Exiting."));
            delete TheVersion;
            TheVersion = NULL;
            return exitcode;
        }
        
        DEBUG_LOG(("Starting Command & Conquer: Generals Zero Hour on macOS"));
        
        // Run the game main loop
        exitcode = GameMain();
        
        delete TheVersion;
        TheVersion = NULL;
    }
    catch (...)
    {
        DEBUG_LOG(("Unhandled exception in main()"));
    }
    
    return exitcode;
}

#endif // __APPLE__
