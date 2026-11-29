cmake_minimum_required(VERSION 4.3)
project(src)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(src
        main.cpp
        Matrixes.cpp
        Matrixes.h
)

target_include_directories(src PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
)