cmake_minimum_required(VERSION 3.14)
project(TicTacToe CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(tictactoe_core
    src/Board.cpp
    src/HumanPlayer.cpp
    src/ComputerPlayer.cpp
    src/Strategies.cpp
    src/Game.cpp
)
target_include_directories(tictactoe_core PUBLIC include)

add_executable(tictactoe src/main.cpp)
target_link_libraries(tictactoe tictactoe_core)

enable_testing()
add_executable(tests tests/tests.cpp)
target_link_libraries(tests tictactoe_core)
add_test(NAME all_tests COMMAND tests)
