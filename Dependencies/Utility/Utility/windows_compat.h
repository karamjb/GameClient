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

// This file provides Windows API compatibility types and functions for non-Windows platforms.
// It enables the codebase to compile on macOS and Linux with minimal changes.
#pragma once

#ifndef _WIN32

#include <cstdint>
#include <cstddef>
#include <cstring>
#include <cstdio>
#include <cstdlib>
#include <pthread.h>
#include <sys/stat.h>
#include <dirent.h>
#include <unistd.h>
#include <dlfcn.h>

// Basic Windows types
typedef int32_t BOOL;
typedef int32_t LONG;
typedef uint32_t DWORD;
typedef uint16_t WORD;
typedef uint8_t BYTE;
typedef int32_t INT;
typedef uint32_t UINT;
typedef int64_t LONGLONG;
typedef uint64_t ULONGLONG;
typedef void* LPVOID;
typedef const void* LPCVOID;
typedef void* PVOID;
typedef void* HANDLE;
typedef void* HWND;
typedef void* HDC;
typedef void* HINSTANCE;
typedef void* HMODULE;
typedef void* HBITMAP;
typedef void* HICON;
typedef void* HCURSOR;
typedef void* HBRUSH;
typedef void* HFONT;
typedef void* HRGN;
typedef void* HPALETTE;
typedef void* HMENU;
typedef void* HGLOBAL;
typedef void* HLOCAL;
typedef uintptr_t WPARAM;
typedef intptr_t LPARAM;
typedef intptr_t LRESULT;
typedef uint32_t COLORREF;
typedef int32_t HRESULT;
typedef uint32_t ATOM;

#ifndef TRUE
#define TRUE 1
#endif
#ifndef FALSE
#define FALSE 0
#endif
#ifndef NULL
#define NULL nullptr
#endif

#define INVALID_HANDLE_VALUE ((HANDLE)(intptr_t)-1)
#define MAX_PATH 260

// Calling conventions (no-ops on non-Windows)
#define WINAPI
#define APIENTRY
#define CALLBACK
#define PASCAL
#define STDCALL
#define __stdcall

// Structure packing
#define PACKED __attribute__((packed))

// Inline assembly marker (not supported)
#define __asm__(...) 

// RECT structure
typedef struct tagRECT {
    LONG left;
    LONG top;
    LONG right;
    LONG bottom;
} RECT, *PRECT, *LPRECT;

// POINT structure
typedef struct tagPOINT {
    LONG x;
    LONG y;
} POINT, *PPOINT, *LPPOINT;

// SIZE structure
typedef struct tagSIZE {
    LONG cx;
    LONG cy;
} SIZE, *PSIZE, *LPSIZE;

// GUID structure
typedef struct _GUID {
    uint32_t Data1;
    uint16_t Data2;
    uint16_t Data3;
    uint8_t  Data4[8];
} GUID;

// LARGE_INTEGER union
typedef union _LARGE_INTEGER {
    struct {
        DWORD LowPart;
        LONG HighPart;
    };
    struct {
        DWORD LowPart;
        LONG HighPart;
    } u;
    LONGLONG QuadPart;
} LARGE_INTEGER, *PLARGE_INTEGER;

// FILETIME structure
typedef struct _FILETIME {
    DWORD dwLowDateTime;
    DWORD dwHighDateTime;
} FILETIME, *PFILETIME, *LPFILETIME;

// Critical Section (using pthread mutex)
typedef struct _CRITICAL_SECTION {
    pthread_mutex_t mutex;
} CRITICAL_SECTION, *LPCRITICAL_SECTION;

inline void InitializeCriticalSection(LPCRITICAL_SECTION cs) {
    pthread_mutex_init(&cs->mutex, NULL);
}
inline void DeleteCriticalSection(LPCRITICAL_SECTION cs) {
    pthread_mutex_destroy(&cs->mutex);
}
inline void EnterCriticalSection(LPCRITICAL_SECTION cs) {
    pthread_mutex_lock(&cs->mutex);
}
inline void LeaveCriticalSection(LPCRITICAL_SECTION cs) {
    pthread_mutex_unlock(&cs->mutex);
}
inline BOOL TryEnterCriticalSection(LPCRITICAL_SECTION cs) {
    return pthread_mutex_trylock(&cs->mutex) == 0 ? TRUE : FALSE;
}

// File attributes
#define FILE_ATTRIBUTE_NORMAL    0x00000080
#define FILE_ATTRIBUTE_DIRECTORY 0x00000010
#define FILE_ATTRIBUTE_READONLY  0x00000001

// Error codes
#define S_OK ((HRESULT)0)
#define S_FALSE ((HRESULT)1)
#define E_FAIL ((HRESULT)0x80004005)
#define E_OUTOFMEMORY ((HRESULT)0x8007000E)
#define E_INVALIDARG ((HRESULT)0x80070057)
#define E_NOTIMPL ((HRESULT)0x80004001)
#define SUCCEEDED(hr) ((HRESULT)(hr) >= 0)
#define FAILED(hr) ((HRESULT)(hr) < 0)

// Path manipulation
inline void _splitpath(const char* path, char* drive, char* dir, char* fname, char* ext) {
    if (drive) drive[0] = '\0';
    
    const char* lastSlash = strrchr(path, '/');
    const char* lastDot = strrchr(path, '.');
    
    if (dir) {
        if (lastSlash) {
            size_t len = lastSlash - path + 1;
            strncpy(dir, path, len);
            dir[len] = '\0';
        } else {
            dir[0] = '\0';
        }
    }
    
    const char* fnameStart = lastSlash ? lastSlash + 1 : path;
    if (fname) {
        if (lastDot && lastDot > fnameStart) {
            size_t len = lastDot - fnameStart;
            strncpy(fname, fnameStart, len);
            fname[len] = '\0';
        } else {
            strcpy(fname, fnameStart);
        }
    }
    
    if (ext) {
        if (lastDot && lastDot > fnameStart) {
            strcpy(ext, lastDot);
        } else {
            ext[0] = '\0';
        }
    }
}

inline void _makepath(char* path, const char* drive, const char* dir, const char* fname, const char* ext) {
    path[0] = '\0';
    if (dir && dir[0]) {
        strcat(path, dir);
        size_t len = strlen(path);
        if (len > 0 && path[len-1] != '/') {
            strcat(path, "/");
        }
    }
    if (fname) strcat(path, fname);
    if (ext && ext[0]) {
        if (ext[0] != '.') strcat(path, ".");
        strcat(path, ext);
    }
}

// File operations
inline BOOL DeleteFileA(const char* lpFileName) {
    return unlink(lpFileName) == 0 ? TRUE : FALSE;
}

inline BOOL CreateDirectoryA(const char* lpPathName, void* lpSecurityAttributes) {
    return mkdir(lpPathName, 0755) == 0 ? TRUE : FALSE;
}

inline BOOL SetCurrentDirectoryA(const char* lpPathName) {
    return chdir(lpPathName) == 0 ? TRUE : FALSE;
}
#define SetCurrentDirectory SetCurrentDirectoryA

inline DWORD GetCurrentDirectoryA(DWORD nBufferLength, char* lpBuffer) {
    if (getcwd(lpBuffer, nBufferLength) != NULL) {
        return strlen(lpBuffer);
    }
    return 0;
}

#ifdef __APPLE__
extern "C" int _NSGetExecutablePath(char* buf, uint32_t* bufsize);
#endif

inline DWORD GetModuleFileNameA(HMODULE hModule, char* lpFilename, DWORD nSize) {
#ifdef __APPLE__
    uint32_t size = nSize;
    if (_NSGetExecutablePath(lpFilename, &size) == 0) {
        return strlen(lpFilename);
    }
#else
    ssize_t len = readlink("/proc/self/exe", lpFilename, nSize - 1);
    if (len != -1) {
        lpFilename[len] = '\0';
        return len;
    }
#endif
    return 0;
}
#define GetModuleFileName GetModuleFileNameA

// Dynamic library loading
inline HMODULE LoadLibraryA(const char* lpLibFileName) {
    return dlopen(lpLibFileName, RTLD_NOW);
}
#define LoadLibrary LoadLibraryA

inline BOOL FreeLibrary(HMODULE hLibModule) {
    return dlclose(hLibModule) == 0 ? TRUE : FALSE;
}

inline void* GetProcAddress(HMODULE hModule, const char* lpProcName) {
    return dlsym(hModule, lpProcName);
}

// Message box (stub)
#define MB_OK 0x00000000
#define MB_OKCANCEL 0x00000001
#define MB_YESNO 0x00000004
#define MB_ICONERROR 0x00000010
#define MB_ICONWARNING 0x00000030
#define MB_ICONINFORMATION 0x00000040

#define IDOK 1
#define IDCANCEL 2
#define IDYES 6
#define IDNO 7

inline int MessageBoxA(HWND hWnd, const char* lpText, const char* lpCaption, UINT uType) {
    fprintf(stderr, "[%s] %s\n", lpCaption ? lpCaption : "Message", lpText ? lpText : "");
    return IDOK;
}
#define MessageBox MessageBoxA

// Registry stubs (no registry on Unix)
typedef void* HKEY;
#define HKEY_LOCAL_MACHINE ((HKEY)(uintptr_t)0x80000002)
#define HKEY_CURRENT_USER ((HKEY)(uintptr_t)0x80000001)
#define ERROR_SUCCESS 0
#define REG_SZ 1

inline LONG RegOpenKeyExA(HKEY, const char*, DWORD, DWORD, HKEY*) { return 1; }
inline LONG RegQueryValueExA(HKEY, const char*, DWORD*, DWORD*, BYTE*, DWORD*) { return 1; }
inline LONG RegCloseKey(HKEY) { return 0; }

// GDI stubs
inline COLORREF RGB(BYTE r, BYTE g, BYTE b) {
    return ((COLORREF)r) | ((COLORREF)g << 8) | ((COLORREF)b << 16);
}
inline BYTE GetRValue(COLORREF c) { return (BYTE)(c); }
inline BYTE GetGValue(COLORREF c) { return (BYTE)(c >> 8); }
inline BYTE GetBValue(COLORREF c) { return (BYTE)(c >> 16); }

// Memory functions
inline LPVOID GlobalAlloc(UINT uFlags, size_t dwBytes) {
    return malloc(dwBytes);
}
inline LPVOID GlobalLock(HGLOBAL hMem) { return hMem; }
inline BOOL GlobalUnlock(HGLOBAL hMem) { return TRUE; }
inline HGLOBAL GlobalFree(HGLOBAL hMem) { free(hMem); return NULL; }

// ZeroMemory / CopyMemory macros
#define ZeroMemory(dest, size) memset((dest), 0, (size))
#define CopyMemory(dest, src, size) memcpy((dest), (src), (size))
#define FillMemory(dest, size, fill) memset((dest), (fill), (size))
#define MoveMemory(dest, src, size) memmove((dest), (src), (size))

// min/max macros
#ifndef min
#define min(a, b) ((a) < (b) ? (a) : (b))
#endif
#ifndef max
#define max(a, b) ((a) > (b) ? (a) : (b))
#endif

// MAKEWORD/MAKELONG macros
#define MAKEWORD(a, b) ((WORD)(((BYTE)(a)) | ((WORD)((BYTE)(b))) << 8))
#define MAKELONG(a, b) ((LONG)(((WORD)(a)) | ((DWORD)((WORD)(b))) << 16))
#define LOWORD(l) ((WORD)(l))
#define HIWORD(l) ((WORD)(((DWORD)(l) >> 16) & 0xFFFF))
#define LOBYTE(w) ((BYTE)(w))
#define HIBYTE(w) ((BYTE)(((WORD)(w) >> 8) & 0xFF))

#endif // _WIN32
