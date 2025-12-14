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
//  SDL-based local file system for macOS and Linux platforms                 //
////////////////////////////////////////////////////////////////////////////////

#pragma once

#include "Common/LocalFileSystem.h"

//-------------------------------------------------------------------------------------------------
/** SDL-based local file system implementation (uses POSIX APIs) */
//-------------------------------------------------------------------------------------------------
class SDLLocalFileSystem : public LocalFileSystem
{
public:
    SDLLocalFileSystem();
    virtual ~SDLLocalFileSystem();

    virtual void init(void);
    virtual void reset(void);
    virtual void update(void);

    virtual File* openFile(const Char* filename, Int access = 0);
    virtual Bool doesFileExist(const Char* filename) const;
    virtual void getFileListInDirectory(const AsciiString& currentDirectory, 
                                        const AsciiString& originalDirectory,
                                        const AsciiString& searchName,
                                        FilenameList& filenameList,
                                        Bool searchSubdirectories) const;
    virtual Bool getFileInfo(const AsciiString& filename, FileInfo* fileInfo) const;
    virtual Bool createDirectory(const AsciiString& directory);
};
