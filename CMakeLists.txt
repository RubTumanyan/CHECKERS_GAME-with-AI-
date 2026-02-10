cmake_minimum_required(VERSION 3.20)
project(Checkers)

set(CMAKE_CXX_STANDARD 20)

include_directories(${PROJECT_SOURCE_DIR})

add_executable(Checkers
        main.cpp
        engine.cpp
        ai.cpp
)


