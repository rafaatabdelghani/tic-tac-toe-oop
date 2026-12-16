cmake_minimum_required(VERSION 3.16)
project(TicTacToe VERSION 2.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()

# ---- Core game logic (no dependencies) ---------------------------------------
add_library(ttt_core STATIC
  src/Board.cpp
  src/Strategies.cpp
  src/RandomStrategy.cpp
  src/MediumStrategy.cpp
  src/MinimaxStrategy.cpp
  src/HumanPlayer.cpp
  src/ComputerPlayer.cpp
  src/ConsoleRenderer.cpp
  src/Game.cpp
  src/GameSession.cpp
)
target_include_directories(ttt_core PUBLIC include)

if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
  target_compile_options(ttt_core PUBLIC -Wall -Wextra -Wpedantic -Wshadow -Wconversion)
elseif(MSVC)
  target_compile_options(ttt_core PUBLIC /W4 /utf-8)
endif()

# ---- Console game + tests ----------------------------------------------------
add_executable(tictactoe src/main.cpp)
target_link_libraries(tictactoe PRIVATE ttt_core)

add_executable(ttt_tests tests/test_main.cpp)
target_include_directories(ttt_tests PRIVATE tests)
target_link_libraries(ttt_tests PRIVATE ttt_core)

enable_testing()
add_test(NAME ttt_tests COMMAND ttt_tests)

# ---- Qt 6 GUI (optional: built only when Qt 6 Widgets is installed) ----------
find_package(Qt6 QUIET COMPONENTS Widgets)
if(Qt6_FOUND)
  set(CMAKE_AUTOMOC ON)
  add_executable(tictactoe_gui
    gui/main_gui.cpp
    gui/MainWindow.cpp
    gui/MainWindow.hpp
    gui/BoardWidget.cpp
    gui/BoardWidget.hpp
    gui/Theme.hpp
  )
  target_include_directories(tictactoe_gui PRIVATE gui)
  target_link_libraries(tictactoe_gui PRIVATE ttt_core Qt6::Widgets)
  message(STATUS "Qt ${Qt6_VERSION} found: building tictactoe_gui")
else()
  message(STATUS "Qt 6 not found: skipping tictactoe_gui (sudo apt install qt6-base-dev)")
endif()
