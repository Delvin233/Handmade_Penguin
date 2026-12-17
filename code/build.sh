#!/bin/bash
#
mkdir -p ../build
pushd ../build
c++ ../code/main.cpp -o handmadehero -g "$(pkg-config --cflags --libs sdl3)"
# g++ ../code/main.cpp -o handmadehero -g $(sdl2-config --cflags --libs)
popd

# Run the file
../build/handmadehero
