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
//  SDL-based main entry point for macOS and Linux platforms                  //
//  This replaces WinMain.cpp for cross-platform support                      //
////////////////////////////////////////////////////////////////////////////////

#include <SDL2/SDL.h>
#include <cstdlib>
#include <cstdio>
#include <cstring>
#include <signal.h>

#ifdef __APPLE__
#include <mach-o/dyld.h>
#endif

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
#include "Common/version.h"
#include "GameClient/ClientInstance.h"
#include "GameClient/InGameUI.h"
#include "GameClient/GameClient.h"
#include "GameLogic/GameLogic.h"
#include "GameClient/Mouse.h"
#include "SDLDevice/Common/SDLGameEngine.h"
#include "BuildVersion.h"
#include "GeneratedVersion.h"

// Globals
SDL_Window* ApplicationWindow = nullptr;
static bool isSDLMainActive = true;
static bool gInitializing = false;

const Char* g_strFile = "data/Generals.str";
const Char* g_csfFile = "data/%s/Generals.csf";
const char* gAppPrefix = "";

// Critical sections for thread safety
static CriticalSection critSec1, critSec2, critSec3, critSec4, critSec5;

//-------------------------------------------------------------------------------------------------
/** Signal handler for crashes */
//-------------------------------------------------------------------------------------------------
static void signalHandler(int sig)
{
    const char* sigName = "Unknown";
    switch (sig) {
        case SIGSEGV: sigName = "SIGSEGV"; break;
        case SIGBUS: sigName = "SIGBUS"; break;
        case SIGFPE: sigName = "SIGFPE"; break;
        case SIGABRT: sigName = "SIGABRT"; break;
    }
    
    fprintf(stderr, "Fatal signal received: %s (%d)\n", sigName, sig);
    
    // TODO: Generate crash dump
    
    exit(EXIT_FAILURE);
}

//-------------------------------------------------------------------------------------------------
/** Initialize the application window */
//-------------------------------------------------------------------------------------------------
static bool initializeAppWindow(bool runWindowed)
{
    int startWidth = DEFAULT_DISPLAY_WIDTH;
    int startHeight = DEFAULT_DISPLAY_HEIGHT;
    
    Uint32 windowFlags = SDL_WINDOW_OPENGL | SDL_WINDOW_SHOWN;
    
    if (!runWindowed) {
        windowFlags |= SDL_WINDOW_FULLSCREEN_DESKTOP;
    } else {
        windowFlags |= SDL_WINDOW_RESIZABLE;
    }
    
    gInitializing = true;
    
    // Create window
    ApplicationWindow = SDL_CreateWindow(
        "Command and Conquer Generals",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        startWidth,
        startHeight,
        windowFlags
    );
    
    if (!ApplicationWindow) {
        fprintf(stderr, "Failed to create SDL window: %s\n", SDL_GetError());
        return false;
    }
    
    // Create OpenGL context
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 2);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 1);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);
    
    SDL_GLContext glContext = SDL_GL_CreateContext(ApplicationWindow);
    if (!glContext) {
        fprintf(stderr, "Failed to create OpenGL context: %s\n", SDL_GetError());
        SDL_DestroyWindow(ApplicationWindow);
        ApplicationWindow = nullptr;
        return false;
    }
    
    // Enable VSync
    SDL_GL_SetSwapInterval(1);
    
    gInitializing = false;
    
    return true;
}

//-------------------------------------------------------------------------------------------------
/** Get the executable directory */
//-------------------------------------------------------------------------------------------------
static bool getExecutableDirectory(char* buffer, size_t bufferSize)
{
#ifdef __APPLE__
    uint32_t size = bufferSize;
    if (_NSGetExecutablePath(buffer, &size) == 0) {
        // Remove the executable name to get directory
        char* lastSlash = strrchr(buffer, '/');
        if (lastSlash) {
            *lastSlash = '\0';
        }
        return true;
    }
#else
    ssize_t len = readlink("/proc/self/exe", buffer, bufferSize - 1);
    if (len != -1) {
        buffer[len] = '\0';
        char* lastSlash = strrchr(buffer, '/');
        if (lastSlash) {
            *lastSlash = '\0';
        }
        return true;
    }
#endif
    return false;
}

//-------------------------------------------------------------------------------------------------
/** Create the game engine */
//-------------------------------------------------------------------------------------------------
GameEngine* CreateGameEngine(void)
{
    SDLGameEngine* engine = NEW SDLGameEngine;
    engine->setSDLWindow(ApplicationWindow);
    engine->setIsActive(isSDLMainActive);
    return engine;
}

//-------------------------------------------------------------------------------------------------
/** Main entry point */
//-------------------------------------------------------------------------------------------------
int main(int argc, char* argv[])
{
    int exitcode = EXIT_FAILURE;
    
    // Install signal handlers
    signal(SIGSEGV, signalHandler);
    signal(SIGBUS, signalHandler);
    signal(SIGFPE, signalHandler);
    signal(SIGABRT, signalHandler);
    
    try {
        // Initialize critical sections
        TheAsciiStringCriticalSection = &critSec1;
        TheUnicodeStringCriticalSection = &critSec2;
        TheDmaCriticalSection = &critSec3;
        TheMemoryPoolCriticalSection = &critSec4;
        TheDebugLogCriticalSection = &critSec5;
        
        // Initialize memory manager early
        initMemoryManager();
        
        // Set working directory to executable location
        char exeDir[1024];
        if (getExecutableDirectory(exeDir, sizeof(exeDir))) {
            chdir(exeDir);
        }
        
        // Convert argc/argv to command line string for parsing
        // (The existing CommandLine parser expects a Windows-style command line)
        AsciiString cmdLine;
        for (int i = 1; i < argc; i++) {
            if (i > 1) cmdLine.concat(" ");
            cmdLine.concat(argv[i]);
        }
        
        // Parse command line
        CommandLine::parseCommandLineForStartup();
        
        // Initialize SDL
        if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_TIMER | SDL_INIT_EVENTS) < 0) {
            fprintf(stderr, "SDL initialization failed: %s\n", SDL_GetError());
            shutdownMemoryManager();
            return EXIT_FAILURE;
        }
        
        // Initialize application window
        if (!TheGlobalData->m_headless && !initializeAppWindow(TheGlobalData->m_windowed)) {
            SDL_Quit();
            shutdownMemoryManager();
            return EXIT_FAILURE;
        }
        
        // Set up version info
        TheVersion = NEW Version;
        TheVersion->setVersion(VERSION_MAJOR, VERSION_MINOR, VERSION_BUILDNUM, VERSION_LOCALBUILDNUM,
            AsciiString(VERSION_BUILDUSER), AsciiString(VERSION_BUILDLOC),
            AsciiString(__TIME__), AsciiString(__DATE__));
        
        // Check for another running instance
        if (!rts::ClientInstance::initialize()) {
            DEBUG_LOG(("Generals is already running...Bail!"));
            delete TheVersion;
            TheVersion = nullptr;
            if (ApplicationWindow) {
                SDL_DestroyWindow(ApplicationWindow);
            }
            SDL_Quit();
            shutdownMemoryManager();
            return EXIT_FAILURE;
        }
        
        DEBUG_LOG(("Create Generals instance check okay."));
        DEBUG_LOG(("CRC message is %d", GameMessage::MSG_LOGIC_CRC));
        
        // Run the game main loop
        exitcode = GameMain();
        
        delete TheVersion;
        TheVersion = nullptr;
        
#ifdef MEMORYPOOL_DEBUG
        TheMemoryPoolFactory->debugMemoryReport(REPORT_POOLINFO | REPORT_POOL_OVERFLOW | REPORT_SIMPLE_LEAKS, 0, 0);
#endif
#if defined(RTS_DEBUG)
        TheMemoryPoolFactory->memoryPoolUsageReport("AAAMemStats");
#endif
        
        shutdownMemoryManager();
        
    } catch (const std::exception& e) {
        fprintf(stderr, "Exception: %s\n", e.what());
    } catch (...) {
        fprintf(stderr, "Unknown exception caught\n");
    }
    
    // Cleanup SDL
    if (ApplicationWindow) {
        SDL_DestroyWindow(ApplicationWindow);
        ApplicationWindow = nullptr;
    }
    SDL_Quit();
    
    TheUnicodeStringCriticalSection = nullptr;
    TheDmaCriticalSection = nullptr;
    TheMemoryPoolCriticalSection = nullptr;
    
    return exitcode;
}
