#!/usr/bin/env sh
# Builds everything (console game, tests, Qt GUI) with CMake and runs the GUI.
#   Needs:  sudo apt install -y cmake qt6-base-dev fonts-dejavu-core
set -eu
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j"$(nproc 2>/dev/null || echo 2)"
./build/ttt_tests | tail -1
if [ -x build/tictactoe_gui ]; then
  echo "Starting the GUI ..."
  ./build/tictactoe_gui
else
  echo "Qt 6 was not found, so the GUI was not built."
  echo "Install it with: sudo apt install -y qt6-base-dev"
fi
