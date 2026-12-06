cmake_minimum_required(VERSION 3.28)

project(simpleGraphLib)

add_library(simpleGraphLib
    src/simpleGraph.cpp
    src/renderer.cpp
)

target_include_directories(simpleGraphLib
    PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include)