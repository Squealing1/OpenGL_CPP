#!/bin/sh
# Makes a debug build of the project
mkdir -p build
cd build/
cmake -DCMAKE_BUILD_TYPE=Debug ..; cmake --build .
