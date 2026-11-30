cmake_minimum_required(VERSION 3.16)

project(Gomoku LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(gomoku
    main.cpp
    board_func/board.cpp
    MCTS_func/MCTS.cpp
)
