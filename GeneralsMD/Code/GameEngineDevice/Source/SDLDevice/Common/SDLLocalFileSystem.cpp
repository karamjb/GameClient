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
//  SDL-based local file system implementation using POSIX APIs               //
////////////////////////////////////////////////////////////////////////////////

#include <sys/stat.h>
#include <dirent.h>
#include <unistd.h>
#include <cstring>
#include <cstdio>

#include "SDLDevice/Common/SDLLocalFileSystem.h"
#include "Common/LocalFile.h"

//-------------------------------------------------------------------------------------------------
SDLLocalFileSystem::SDLLocalFileSystem()
{
}

//-------------------------------------------------------------------------------------------------
SDLLocalFileSystem::~SDLLocalFileSystem()
{
}

//-------------------------------------------------------------------------------------------------
void SDLLocalFileSystem::init(void)
{
    LocalFileSystem::init();
}

//-------------------------------------------------------------------------------------------------
void SDLLocalFileSystem::reset(void)
{
    LocalFileSystem::reset();
}

//-------------------------------------------------------------------------------------------------
void SDLLocalFileSystem::update(void)
{
    LocalFileSystem::update();
}

//-------------------------------------------------------------------------------------------------
File* SDLLocalFileSystem::openFile(const Char* filename, Int access)
{
    LocalFile* file = NEW LocalFile;
    
    if (file->open(filename, access)) {
        return file;
    }
    
    delete file;
    return nullptr;
}

//-------------------------------------------------------------------------------------------------
Bool SDLLocalFileSystem::doesFileExist(const Char* filename) const
{
    struct stat st;
    return stat(filename, &st) == 0 ? TRUE : FALSE;
}

//-------------------------------------------------------------------------------------------------
void SDLLocalFileSystem::getFileListInDirectory(
    const AsciiString& currentDirectory,
    const AsciiString& originalDirectory,
    const AsciiString& searchName,
    FilenameList& filenameList,
    Bool searchSubdirectories) const
{
    DIR* dir = opendir(currentDirectory.str());
    if (!dir) {
        return;
    }

    struct dirent* entry;
    while ((entry = readdir(dir)) != nullptr) {
        // Skip . and ..
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
            continue;
        }

        AsciiString fullPath = currentDirectory;
        if (!fullPath.isEmpty() && fullPath.getCharAt(fullPath.getLength() - 1) != '/') {
            fullPath.concat("/");
        }
        fullPath.concat(entry->d_name);

        struct stat st;
        if (stat(fullPath.str(), &st) == 0) {
            if (S_ISDIR(st.st_mode)) {
                if (searchSubdirectories) {
                    getFileListInDirectory(fullPath, originalDirectory, searchName, 
                                          filenameList, searchSubdirectories);
                }
            } else if (S_ISREG(st.st_mode)) {
                // TODO: Pattern matching for searchName
                filenameList.push_back(fullPath);
            }
        }
    }

    closedir(dir);
}

//-------------------------------------------------------------------------------------------------
Bool SDLLocalFileSystem::getFileInfo(const AsciiString& filename, FileInfo* fileInfo) const
{
    struct stat st;
    if (stat(filename.str(), &st) != 0) {
        return FALSE;
    }

    if (fileInfo) {
        fileInfo->fileSize = st.st_size;
        fileInfo->writeTime = st.st_mtime;
    }

    return TRUE;
}

//-------------------------------------------------------------------------------------------------
Bool SDLLocalFileSystem::createDirectory(const AsciiString& directory)
{
    return mkdir(directory.str(), 0755) == 0 ? TRUE : FALSE;
}
