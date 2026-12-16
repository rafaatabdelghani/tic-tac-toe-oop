#!/usr/bin/env sh
# Plain clang++ build (no CMake needed).
#   ./build.sh          build game + tests and run the tests
#   ./build.sh game     build only the game
set -eu

CXX="${CXX:-clang++}"
FLAGS="-std=c++20 -Wall -Wextra -Wpedantic -Wshadow -Wconversion -O2 -Iinclude"
CORE="src/Board.cpp src/Strategies.cpp src/RandomStrategy.cpp src/MediumStrategy.cpp \
      src/MinimaxStrategy.cpp src/HumanPlayer.cpp src/ComputerPlayer.cpp \
      src/ConsoleRenderer.cpp src/Game.cpp src/GameSession.cpp"

# Windows (MSYS2 / Git Bash / Cygwin) needs the .exe extension to run binaries.
EXE=""
case "$(uname -s)" in
  MINGW*|MSYS*|CYGWIN*) EXE=".exe" ;;
esac

mkdir -p bin
echo "Building bin/tictactoe$EXE ..."
# shellcheck disable=SC2086
$CXX $FLAGS $CORE src/main.cpp -o "bin/tictactoe$EXE"

if [ "${1:-}" != "game" ]; then
  echo "Building bin/ttt_tests$EXE ..."
  # shellcheck disable=SC2086
  $CXX $FLAGS -Itests $CORE tests/test_main.cpp -o "bin/ttt_tests$EXE"
  "./bin/ttt_tests$EXE"
fi
echo "Done. Run ./bin/tictactoe$EXE to play."
