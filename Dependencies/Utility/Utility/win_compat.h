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

// This file provides Windows API compatibility for non-Windows platforms
#pragma once

#ifndef _WIN32

#include <cstdint>
#include <cstddef>

// Windows basic types
typedef uint8_t BYTE;
typedef uint16_t WORD;
typedef uint32_t DWORD;
typedef int32_t LONG;
typedef uint32_t UINT;
typedef int INT;
typedef unsigned long ULONG;
typedef void* PVOID;
typedef void* LPVOID;
typedef const void* LPCVOID;
typedef void* HANDLE;
typedef void* HWND;
typedef void* HINSTANCE;
typedef void* HMODULE;
typedef void* HDC;
typedef void* HGLRC;
typedef long HRESULT;
typedef int BOOL;
typedef void* LPVOID;

#ifndef TRUE
#define TRUE 1
#endif

#ifndef FALSE
#define FALSE 0
#endif

#ifndef NULL
#define NULL nullptr
#endif

// Common Windows constants
#define MAX_PATH 260
#define INFINITE 0xFFFFFFFF

// HRESULT values
#define S_OK ((HRESULT)0L)
#define S_FALSE ((HRESULT)1L)
#define E_FAIL ((HRESULT)0x80004005L)
#define E_NOTIMPL ((HRESULT)0x80004001L)
#define SUCCEEDED(hr) (((HRESULT)(hr)) >= 0)
#define FAILED(hr) (((HRESULT)(hr)) < 0)

// Windows message box stub
#define MB_OK 0x00000000L
#define MB_ICONERROR 0x00000010L
#define MB_ICONWARNING 0x00000030L
#define MB_ICONINFORMATION 0x00000040L
#define IDOK 1

inline int MessageBoxA(HWND, const char* text, const char* caption, unsigned int)
{
    printf("[%s] %s\n", caption ? caption : "MessageBox", text ? text : "");
    return IDOK;
}

// Critical section (use pthread mutex)
#include <pthread.h>

typedef struct _CRITICAL_SECTION {
    pthread_mutex_t mutex;
} CRITICAL_SECTION;

inline void InitializeCriticalSection(CRITICAL_SECTION* cs)
{
    pthread_mutex_init(&cs->mutex, nullptr);
}

inline void DeleteCriticalSection(CRITICAL_SECTION* cs)
{
    pthread_mutex_destroy(&cs->mutex);
}

inline void EnterCriticalSection(CRITICAL_SECTION* cs)
{
    pthread_mutex_lock(&cs->mutex);
}

inline void LeaveCriticalSection(CRITICAL_SECTION* cs)
{
    pthread_mutex_unlock(&cs->mutex);
}

// File attributes
#define FILE_ATTRIBUTE_DIRECTORY 0x10
#define FILE_ATTRIBUTE_NORMAL 0x80
#define INVALID_FILE_ATTRIBUTES ((DWORD)-1)

// Key codes (basic mapping, may need expansion)
#define VK_SHIFT 0x10
#define VK_CONTROL 0x11
#define VK_MENU 0x12
#define VK_ESCAPE 0x1B
#define VK_SPACE 0x20
#define VK_LEFT 0x25
#define VK_UP 0x26
#define VK_RIGHT 0x27
#define VK_DOWN 0x28

// Debugging
#ifdef __APPLE__
#include <sys/syslog.h>
inline void OutputDebugStringA(const char* str)
{
    if (str) {
        syslog(LOG_DEBUG, "%s", str);
        fprintf(stderr, "%s", str);
    }
}
#else
inline void OutputDebugStringA(const char* str)
{
    if (str) {
        fprintf(stderr, "%s", str);
    }
}
#endif

#define OutputDebugString OutputDebugStringA

// Misc functions
inline void* GlobalAlloc(unsigned int, size_t size)
{
    return malloc(size);
}

inline void* GlobalFree(void* ptr)
{
    free(ptr);
    return nullptr;
}

inline void* GlobalLock(void* ptr)
{
    return ptr;
}

inline BOOL GlobalUnlock(void*)
{
    return TRUE;
}

// Clipboard
#define GMEM_MOVEABLE 0x0002

// Registry stubs (not implemented for non-Windows)
#define HKEY_LOCAL_MACHINE ((HANDLE)0x80000002)
#define HKEY_CURRENT_USER ((HANDLE)0x80000001)
#define KEY_READ 0x20019
#define ERROR_SUCCESS 0L

inline LONG RegOpenKeyExA(HANDLE, const char*, DWORD, DWORD, HANDLE*)
{
    return ERROR_SUCCESS; // Stub: always fail gracefully
}

inline LONG RegQueryValueExA(HANDLE, const char*, DWORD*, DWORD*, BYTE*, DWORD*)
{
    return ERROR_SUCCESS; // Stub: always fail gracefully
}

inline LONG RegCloseKey(HANDLE)
{
    return ERROR_SUCCESS;
}

#endif // !_WIN32
