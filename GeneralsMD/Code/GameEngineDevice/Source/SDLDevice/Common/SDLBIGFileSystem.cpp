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
//  SDL-based BIG file system implementation                                  //
//  Note: BIG file format is the same across platforms                        //
////////////////////////////////////////////////////////////////////////////////

#include "SDLDevice/Common/SDLBIGFileSystem.h"

//-------------------------------------------------------------------------------------------------
SDLBIGFileSystem::SDLBIGFileSystem()
{
}

//-------------------------------------------------------------------------------------------------
SDLBIGFileSystem::~SDLBIGFileSystem()
{
}

//-------------------------------------------------------------------------------------------------
void SDLBIGFileSystem::init(void)
{
    ArchiveFileSystem::init();
}

//-------------------------------------------------------------------------------------------------
void SDLBIGFileSystem::reset(void)
{
    ArchiveFileSystem::reset();
}

//-------------------------------------------------------------------------------------------------
void SDLBIGFileSystem::update(void)
{
    ArchiveFileSystem::update();
}

//-------------------------------------------------------------------------------------------------
ArchiveFile* SDLBIGFileSystem::openArchiveFile(const Char* filename)
{
    // TODO: Implement BIG file opening using POSIX file I/O
    // The BIG file format is platform-independent, so we just need to
    // read it using standard file operations
    return nullptr;
}

//-------------------------------------------------------------------------------------------------
void SDLBIGFileSystem::closeArchiveFile(const Char* filename)
{
    // TODO: Implement
}

//-------------------------------------------------------------------------------------------------
void SDLBIGFileSystem::closeAllArchiveFiles(void)
{
    ArchiveFileSystem::closeAllArchiveFiles();
}

//-------------------------------------------------------------------------------------------------
void SDLBIGFileSystem::loadArchiveFileEntries(ArchiveFile* archiveFile)
{
    // TODO: Implement BIG file entry loading
}
