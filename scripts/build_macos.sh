#!/bin/bash
#
# macOS Build Script for Command & Conquer Generals
# 
# This script sets up and builds the game for macOS.
#

set -e

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"
BUILD_DIR="${PROJECT_ROOT}/build_macos"
BUILD_TYPE="${BUILD_TYPE:-Release}"

# Detect architecture
ARCH=$(uname -m)
if [ "$ARCH" = "arm64" ]; then
    TRIPLET="arm64-osx"
else
    TRIPLET="x64-osx"
fi

echo "========================================"
echo " C&C Generals macOS Build Script"
echo "========================================"
echo ""
echo "Project Root: $PROJECT_ROOT"
echo "Build Directory: $BUILD_DIR"
echo "Build Type: $BUILD_TYPE"
echo "Architecture: $ARCH ($TRIPLET)"
echo ""

# Check for required tools
check_tool() {
    if ! command -v "$1" &> /dev/null; then
        echo "Error: $1 is required but not installed."
        echo "Install it with: $2"
        exit 1
    fi
}

check_tool cmake "brew install cmake"
check_tool git "xcode-select --install"

# Check for SDL2
if ! pkg-config --exists sdl2 2>/dev/null; then
    if [ ! -d "$(brew --prefix sdl2 2>/dev/null)" ]; then
        echo "Warning: SDL2 not found. Installing via Homebrew..."
        brew install sdl2
    fi
fi

# Check for OpenAL
if [ ! -d "$(brew --prefix openal-soft 2>/dev/null)" ]; then
    echo "Warning: OpenAL not found. Installing via Homebrew..."
    brew install openal-soft
fi

# Create build directory
mkdir -p "$BUILD_DIR"
cd "$BUILD_DIR"

# Configure with CMake
echo ""
echo "Configuring with CMake..."
echo ""

CMAKE_OPTS=(
    -DCMAKE_BUILD_TYPE="$BUILD_TYPE"
    -DRTS_BUILD_ZEROHOUR=ON
    -DRTS_BUILD_GENERALS=OFF
    -DRTS_BUILD_ZEROHOUR_TOOLS=OFF
)

# Try to find SDL2
if command -v pkg-config &> /dev/null && pkg-config --exists sdl2; then
    echo "Found SDL2 via pkg-config"
elif [ -d "$(brew --prefix sdl2)/lib/cmake/SDL2" ]; then
    CMAKE_OPTS+=(-DSDL2_DIR="$(brew --prefix sdl2)/lib/cmake/SDL2")
fi

# Try to find OpenAL
if [ -d "$(brew --prefix openal-soft)" ]; then
    CMAKE_OPTS+=(-DOPENAL_INCLUDE_DIR="$(brew --prefix openal-soft)/include")
    CMAKE_OPTS+=(-DOPENAL_LIBRARY="$(brew --prefix openal-soft)/lib/libopenal.dylib")
fi

# Check if vcpkg is available
if [ -n "$VCPKG_ROOT" ] && [ -f "$VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake" ]; then
    echo "Using vcpkg from $VCPKG_ROOT"
    CMAKE_OPTS+=(
        -DCMAKE_TOOLCHAIN_FILE="$VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake"
        -DVCPKG_TARGET_TRIPLET="$TRIPLET"
    )
fi

cmake "$PROJECT_ROOT" "${CMAKE_OPTS[@]}"

# Build
echo ""
echo "Building..."
echo ""

NPROC=$(sysctl -n hw.ncpu)
cmake --build . -j"$NPROC"

echo ""
echo "========================================"
echo " Build Complete!"
echo "========================================"
echo ""
echo "Binary location: $BUILD_DIR/GeneralsMD/Code/Main/GeneralsOnlineZH"
echo ""
echo "To run the game, copy the binary to your game data directory"
echo "or specify the data path via command line."
echo ""
