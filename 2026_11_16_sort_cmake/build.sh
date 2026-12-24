#!/bin/bash
set -e

cd "$(dirname "$0")"

# Используем локальные CMake и Ninja, если они находятся в lib/tools.
if [ -x lib/tools/bin/ninja ]; then
    export PATH="$PWD/lib/tools/bin:$PATH"
fi
if [ -x lib/tools/cmake/data/bin/cmake ]; then
    export PATH="$PWD/lib/tools/cmake/data/bin:$PATH"
fi

cmake -S src -B build_ninja -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build_ninja
