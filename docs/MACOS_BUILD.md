# Building Command & Conquer Generals on macOS

This document describes how to build the open-source Command & Conquer Generals/Zero Hour on macOS.

## Prerequisites

### Required Tools

1. **Xcode Command Line Tools**
   ```bash
   xcode-select --install
   ```

2. **CMake** (version 3.25 or later)
   ```bash
   brew install cmake
   ```

3. **vcpkg** (for dependency management)
   ```bash
   git clone https://github.com/Microsoft/vcpkg.git
   cd vcpkg
   ./bootstrap-vcpkg.sh
   export VCPKG_ROOT=$(pwd)
   ```

### Required Dependencies

Install the following via vcpkg with the macOS feature:

```bash
vcpkg install --triplet=arm64-osx --x-feature=macos
# or for Intel Macs:
vcpkg install --triplet=x64-osx --x-feature=macos
```

This will install:
- SDL2 (window management and input)
- OpenAL Soft (audio)
- GLEW (OpenGL extensions)
- zlib (compression)
- FFmpeg (video playback)

Alternatively, install via Homebrew:
```bash
brew install sdl2 openal-soft glew zlib ffmpeg
```

## Building

### Using CMake

1. **Create a build directory:**
   ```bash
   mkdir build && cd build
   ```

2. **Configure with CMake:**
   
   For Apple Silicon (M1/M2/M3):
   ```bash
   cmake .. -DCMAKE_BUILD_TYPE=Release \
            -DCMAKE_TOOLCHAIN_FILE=$VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake \
            -DVCPKG_TARGET_TRIPLET=arm64-osx
   ```
   
   For Intel Macs:
   ```bash
   cmake .. -DCMAKE_BUILD_TYPE=Release \
            -DCMAKE_TOOLCHAIN_FILE=$VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake \
            -DVCPKG_TARGET_TRIPLET=x64-osx
   ```
   
   Without vcpkg (using Homebrew):
   ```bash
   cmake .. -DCMAKE_BUILD_TYPE=Release \
            -DSDL2_DIR=$(brew --prefix sdl2)/lib/cmake/SDL2 \
            -DOPENAL_INCLUDE_DIR=$(brew --prefix openal-soft)/include \
            -DOPENAL_LIBRARY=$(brew --prefix openal-soft)/lib/libopenal.dylib
   ```

3. **Build:**
   ```bash
   cmake --build . -j$(sysctl -n hw.ncpu)
   ```

### Build Options

| Option | Description | Default |
|--------|-------------|---------|
| `RTS_BUILD_ZEROHOUR` | Build Zero Hour | ON |
| `RTS_BUILD_GENERALS` | Build Generals | ON |
| `RTS_BUILD_OPTION_DEBUG` | Enable debug mode | OFF |
| `RTS_BUILD_OPTION_PROFILE` | Enable profiling | OFF |
| `RTS_BUILD_ZEROHOUR_TOOLS` | Build Zero Hour tools | ON |

## Running the Game

### Game Data Requirements

To run the game, you need the original game data files. The easiest way to obtain them is:

1. **Purchase the game** on Steam (Command & Conquer The Ultimate Collection)
2. **Copy the game data** from a Windows installation to your Mac

The game looks for data in the current working directory. Required files include:
- `data/` directory containing game assets
- `*.big` archive files
- `*.ini` configuration files

### Running

```bash
cd /path/to/game/data
/path/to/build/GeneralsMD/Code/Main/GeneralsOnlineZH
```

### Command Line Options

Common options (same as Windows version):
- `-win` - Run in windowed mode
- `-noshellmap` - Skip shell map loading
- `-noaudio` - Disable audio

## Current Status

This macOS port is a work in progress. The following components are:

### Implemented (Stub/Basic)
- ✅ SDL2-based window management
- ✅ SDL2-based event handling
- ✅ OpenGL rendering context initialization
- ✅ OpenAL audio manager stub
- ✅ POSIX file system support
- ✅ Platform compatibility headers

### In Development
- 🔄 OpenGL rendering implementation (replacing DirectX 8)
- 🔄 Full audio implementation
- 🔄 Input handling (keyboard/mouse via SDL)
- 🔄 BIG file archive support

### Not Yet Implemented
- ❌ Full 3D rendering pipeline
- ❌ Shader support
- ❌ Video playback (Bink replacement with FFmpeg)
- ❌ Networking (may work with minimal changes)

## Troubleshooting

### SDL2 not found
Ensure SDL2 is installed and its path is correctly specified:
```bash
brew install sdl2
export SDL2_DIR=$(brew --prefix sdl2)/lib/cmake/SDL2
```

### OpenGL context creation fails
Ensure you have the latest macOS version and Xcode Command Line Tools installed.

### Missing game data
The game requires the original data files. Copy them from a Windows installation.

## Contributing

Contributions to improve the macOS port are welcome! Key areas that need work:

1. **OpenGL Renderer**: Implement the DirectX 8 to OpenGL translation layer
2. **Audio System**: Complete the OpenAL audio manager implementation
3. **Input Handling**: Finish SDL2 keyboard/mouse integration
4. **Testing**: Test with actual game data and report issues

See the main README.md for contribution guidelines.

## Technical Notes

### Architecture

The macOS port uses the following replacements for Windows-specific components:

| Windows | macOS |
|---------|-------|
| Win32 API | SDL2 |
| DirectX 8 | OpenGL 2.1+ |
| DirectInput | SDL2 Events |
| DirectSound/Miles | OpenAL |
| Bink Video | FFmpeg |
| Windows Registry | Config files |
| Win32 File I/O | POSIX I/O |

### Platform Detection

The build system uses `RTS_PLATFORM_MACOS` define for macOS-specific code:

```cpp
#ifdef RTS_PLATFORM_MACOS
    // macOS-specific code
#endif
```

### Entry Point

- Windows: `WinMain()` in `WinMain.cpp`
- macOS: `main()` in `SDL/SDLMain.cpp`
