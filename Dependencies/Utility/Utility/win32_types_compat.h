/*
**  Minimal Win32 type/api compatibility for non-Windows builds.
**
**  This project historically uses Win32 types (DWORD, HANDLE, etc.) across large parts of the
**  codebase. On macOS/Linux we provide lightweight typedefs and a few small helpers so code can
**  compile while platform backends are being ported.
*/
#pragma once

#ifndef _WIN32

#include <cstddef>
#include <cwchar>

// Calling convention / attributes
#ifndef WINAPI
#define WINAPI
#endif
#ifndef CALLBACK
#define CALLBACK
#endif

// Common Win32 scalar types
//
// Note: parts of the legacy codebase also typedef these in `WWLib/bittype.h`.
// To avoid ODR/type-mismatch issues, keep these definitions consistent with that header.
typedef unsigned char BYTE;
typedef unsigned short WORD;
typedef unsigned long DWORD;
typedef unsigned int UINT;
typedef unsigned long ULONG;
typedef int BOOL;

// Common Win32 pointer types
using HANDLE = void*;
using HWND = void*;
using HINSTANCE = void*;
using HMODULE = void*;
using LPVOID = void*;
using LPCVOID = const void*;
using LPSTR = char*;
using LPCSTR = const char*;
using LPWSTR = wchar_t*;
using LPCWSTR = const wchar_t*;

// Common Win32 integer-pointer types
using ULONG_PTR = std::uintptr_t;
using SIZE_T = std::size_t;

// Win32-style constants
#ifndef TRUE
#define TRUE 1
#endif
#ifndef FALSE
#define FALSE 0
#endif

#ifndef INFINITE
#define INFINITE 0xFFFFFFFFu
#endif

#endif // !_WIN32
