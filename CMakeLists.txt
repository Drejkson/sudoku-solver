cmake_minimum_required(VERSION 3.16)
project(sudoku_solver LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(sudoku_solver 
                src/main.cpp
                src/grid.cpp)
target_include_directories(sudoku_solver PRIVATE include)