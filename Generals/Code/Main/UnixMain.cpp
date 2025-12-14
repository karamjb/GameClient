/*
**	Command & Conquer Generals(tm)
**	Copyright 2025 Electronic Arts Inc.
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

// FILE: UnixMain.cpp //////////////////////////////////////////////////////////
//
// Entry point for game application on Unix-like systems (Linux, macOS)
//
///////////////////////////////////////////////////////////////////////////////

// SYSTEM INCLUDES ////////////////////////////////////////////////////////////
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>

// USER INCLUDES //////////////////////////////////////////////////////////////
#include "Lib/BaseType.h"
#include "Common/CommandLine.h"
#include "Common/CriticalSection.h"
#include "Common/GlobalData.h"
#include "Common/GameEngine.h"
#include "Common/GameSounds.h"
#include "Common/Debug.h"
#include "Common/GameMemory.h"
#include "Common/StackDump.h"
#include "Common/MessageStream.h"
#include "Common/Team.h"
#include "GameClient/ClientInstance.h"
#include "GameClient/InGameUI.h"
#include "GameClient/GameClient.h"
#include "GameLogic/GameLogic.h"
#include "Common/version.h"
#include "BuildVersion.h"
#include "GeneratedVersion.h"

// GLOBALS ////////////////////////////////////////////////////////////////////
// Stub globals that might be needed
const Char *g_strFile = "data/Generals.str";
const Char *g_csfFile = "data/%s/Generals.csf";
const char *gAppPrefix = "";

// Necessary to allow memory managers and such to have useful critical sections
static CriticalSection critSec1, critSec2, critSec3, critSec4, critSec5;

// CreateGameEngine ===========================================================
/** Create the GameEngine we're going to use */
//=============================================================================
GameEngine *CreateGameEngine( void )
{
    // TODO: Implement UnixGameEngine or MacGameEngine
    // For now, return NULL or a dummy subclass if GameEngine is abstract
    // Assuming GameEngine is the base class.
    // We probably need a platform specific implementation.
    return NULL; 
}

// main ====================================================================
/** Application entry point */
//=============================================================================
int main(int argc, char **argv)
{
    Int exitcode = 1;
    try {
        TheAsciiStringCriticalSection = &critSec1;
        TheUnicodeStringCriticalSection = &critSec2;
        TheDmaCriticalSection = &critSec3;
        TheMemoryPoolCriticalSection = &critSec4;
        TheDebugLogCriticalSection = &critSec5;

        // initialize the memory manager early
        initMemoryManager();

        CommandLine::parseCommandLineForStartup();

        // Set up version info
        TheVersion = NEW Version;
        TheVersion->setVersion(VERSION_MAJOR, VERSION_MINOR, VERSION_BUILDNUM, VERSION_LOCALBUILDNUM,
            AsciiString(VERSION_BUILDUSER), AsciiString(VERSION_BUILDLOC),
            AsciiString(__TIME__), AsciiString(__DATE__));

        // Stubbing ClientInstance check for now
        // if (!rts::ClientInstance::initialize()) ...

        DEBUG_LOG(("Starting GameMain..."));

        // run the game main loop
        // GameMain is external
        exitcode = GameMain();

        delete TheVersion;
        TheVersion = NULL;

        shutdownMemoryManager();
    }
    catch (...)
    {
        printf("Uncaught exception in main\n");
    }

    TheAsciiStringCriticalSection = NULL;
    TheUnicodeStringCriticalSection = NULL;
    TheDmaCriticalSection = NULL;
    TheMemoryPoolCriticalSection = NULL;
    return exitcode;
}
