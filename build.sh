#!/bin/bash
# Build Clouck with CMake into a platform-specific build directory.
set -e
cd "$(dirname "$0")"

case "$(uname -s)" in
    Darwin) OS=macos ;;
    Linux)  OS=linux ;;
    MINGW*|MSYS*|CYGWIN*) OS=windows ;;
    *) echo "Unsupported OS: $(uname -s)" >&2; exit 1 ;;
esac

BUILD_DIR="build/${OS}"

cmake -B "$BUILD_DIR" -S . -DCMAKE_BUILD_TYPE=Release
cmake --build "$BUILD_DIR" --config Release

echo ""
echo "Build successful! Executable:"
case "$OS" in
    macos)   echo "  ${BUILD_DIR}/Clouck.app/Contents/MacOS/Clouck" ;;
    windows) echo "  ${BUILD_DIR}/Release/Clouck.exe (or ${BUILD_DIR}/Clouck.exe for single-config generators)" ;;
    linux)   echo "  ${BUILD_DIR}/Clouck" ;;
esac
