#!/bin/bash
# Remove all CMake build directories.
set -e
cd "$(dirname "$0")"

rm -rf build Clouck.app
echo "Cleanup complete!"
