#!/bin/bash
# Builds the game and the ready-to-play folder dist/GamingCafe. Needs g++ (WinLibs) and the libraries in $GC (glfw, enet, glad, stb, miniaudio).
set -e; cd "$(dirname "$0")/src"; GC=${GC:-/e/GamingCafe}; mkdir -p ../build/o ../dist/GamingCafe
I="-I$GC/deps/inc -I$GC/deps/glad/include -I$GC/deps/glfw-3.4/include -I$GC/deps/enet-1.3.18/include"
for f in *.cpp; do o=../build/o/${f%.cpp}.o; if [ ! -f $o ] || [ $f -nt $o ] || [ -n "$(find . -name '*.h' -newer $o)" ]; then g++ -std=c++20 -O2 $I -c $f -o $o & fi; done; wait
windres app.rc ../build/o/app.o
g++ ../build/o/*.o $GC/lib/libthird.a -static -s -mwindows -o ../dist/GamingCafe/GamingCafe.exe -lopengl32 -lgdi32 -lws2_32 -lwinmm -lole32 -lshell32 -ladvapi32 -liphlpapi
cp -ru ../data ../CREDITS.txt ../dist/GamingCafe/; echo "dist/GamingCafe is ready"
