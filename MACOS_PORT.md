# macOS Port Guide for Command & Conquer: Generals

This document describes the ongoing effort to port Command & Conquer: Generals and Zero Hour to macOS.

## Current Status

**⚠️ Work in Progress** - This is an initial port framework. The game is not yet fully functional on macOS.

### Completed

✅ **Platform Detection & Build System**
- Updated CMake to detect and configure for macOS
- Added conditional compilation for platform-specific code
- Updated vcpkg dependencies for cross-platform support

✅ **Compatibility Layer**
- Extended `Dependencies/Utility/Utility/compat.h` with macOS-specific implementations
- Added `win_compat.h` for Windows API compatibility on Unix-like systems
- Fixed time functions for macOS (using CLOCK_MONOTONIC instead of CLOCK_BOOTTIME)

✅ **Device Implementations**
- Created `MacOSGameEngine` as macOS equivalent of `Win32GameEngine`
- Implemented SDL2-based keyboard handler (`MacOSKeyboard`)
- Implemented SDL2-based mouse handler (`MacOSMouse`)
- Created OpenAL-based audio manager (`OpenALAudioManager`) to replace Miles Sound System

✅ **Entry Point**
- Created `MacMain.cpp` as macOS entry point (replaces `WinMain.cpp`)
- Updated build system to use correct entry point per platform

### In Progress

🔨 **Graphics Abstraction Layer**
- Need to replace DirectX 8 with cross-platform graphics API
- Options: OpenGL, Vulkan via MoltenVK, or Metal directly
- Current plan: Use SDL2 + OpenGL for initial implementation

### Not Yet Started

❌ **Graphics Renderer**
- Complete replacement of W3D rendering engine's DirectX 8 backend
- Shader translation from HLSL to GLSL/Metal
- Render state management

❌ **Video Playback**
- Bink video support for macOS (may require alternative codec)
- FFmpeg integration testing

❌ **Complete Audio Implementation**
- Full audio event system using OpenAL
- 3D positional audio
- Audio streaming

❌ **Input System Refinement**
- Complete keyboard mapping
- Controller support
- Mouse cursor management

❌ **Platform-Specific Features**
- macOS menu bar integration
- Native file dialogs
- Retina display support

## Building on macOS

### Prerequisites

1. **Install Xcode Command Line Tools:**
   ```bash
   xcode-select --install
   ```

2. **Install vcpkg:**
   ```bash
   git clone https://github.com/Microsoft/vcpkg.git
   cd vcpkg
   ./bootstrap-vcpkg.sh
   export VCPKG_ROOT=$(pwd)
   ```

3. **Install Dependencies:**
   ```bash
   cd /path/to/GeneralsGameCode
   $VCPKG_ROOT/vcpkg install --triplet=arm64-osx  # For Apple Silicon
   # or
   $VCPKG_ROOT/vcpkg install --triplet=x64-osx    # For Intel Macs
   ```

### Build Steps

```bash
mkdir build
cd build
cmake .. -DCMAKE_TOOLCHAIN_FILE=$VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake \
         -DCMAKE_BUILD_TYPE=Release \
         -DRTS_BUILD_ZEROHOUR=ON

cmake --build . --config Release
```

## Technical Architecture

### Platform Abstraction

The port uses a multi-layered approach:

1. **Compatibility Headers** (`Dependencies/Utility/Utility/`)
   - Provide Windows API equivalents on Unix-like systems
   - Handle platform-specific differences (endianness, types, etc.)

2. **Device Layer** (`Code/GameEngineDevice/`)
   - `Win32Device/` - Windows-specific implementations
   - `MacOSDevice/` - macOS-specific implementations  
   - `StdDevice/` - Cross-platform C++17 implementations (file system)

3. **Engine Abstraction** 
   - `Win32GameEngine` - Windows game engine
   - `MacOSGameEngine` - macOS game engine
   - Both implement the abstract `GameEngine` interface

### Key Dependencies

| Windows             | macOS Replacement      | Purpose                |
|---------------------|------------------------|------------------------|
| DirectX 8           | OpenGL/Metal (TBD)     | 3D Graphics            |
| Miles Sound System  | OpenAL                 | Audio                  |
| DirectInput         | SDL2                   | Input (keyboard/mouse) |
| Win32 API           | SDL2 + POSIX           | Window management      |
| Bink                | Bink/FFmpeg            | Video playback         |

## Known Issues

1. **Graphics not implemented** - The game will not render anything yet as the DirectX→OpenGL/Metal translation layer is incomplete
2. **Audio events incomplete** - OpenALAudioManager is a stub, needs full implementation
3. **Missing keyboard mapping** - Key codes need proper translation from SDL to game's internal format
4. **No video playback** - Bink videos need platform-specific codec or FFmpeg fallback
5. **Web browser not supported** - In-game web browser features disabled on macOS

## Contributing

When working on the macOS port:

1. Use the `PLATFORM_MACOS` preprocessor definition for macOS-specific code
2. Place platform-specific implementations in `MacOSDevice/` directories
3. Follow the project's coding guidelines (see `CONTRIBUTING.md`)
4. Add comments with `TheSuperHackers @feature` for new macOS-specific code

## Future Plans

### Short Term
- Complete OpenGL renderer implementation
- Basic audio playback working
- Launch game to main menu

### Medium Term
- Full 3D rendering with shaders
- Complete audio system with 3D positional sound
- In-game functionality (can play matches)

### Long Term
- Metal renderer for better performance
- Native macOS features (menu bar, dialogs, etc.)
- App bundle creation with proper packaging
- Multiplayer testing and optimization

## References

- [SDL2 Documentation](https://wiki.libsdl.org/)
- [OpenAL Programming Guide](https://www.openal.org/documentation/)
- [OpenGL Programming Guide](https://www.khronos.org/opengl/)
- [Project Wiki](https://github.com/TheSuperHackers/GeneralsGameCode/wiki)

---

**Last Updated:** 2025-01-14  
**Status:** Initial Framework Complete, Graphics Layer In Progress
