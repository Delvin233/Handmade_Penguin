#!/bin/bash
#
mkdir -p ../build
pushd ../build
g++ ../code/main.cpp -o handmadehero -g "$(pkg-config --cflags --libs sdl3)"
# g++ ../code/sdl_handmade.cpp -o handmadehero -g "$(pkg-config --cflags --libs sdl3)"
# g++ ../code/sdl_handmade_sdl2.cpp -o handmadehero -g $(sdl2-config --cflags --libs)
popd

# Run the file
../build/handmadehero
