cmake_minimum_required(VERSION 3.28.0)
project(mscecompress LANGUAGES CXX)

add_library(${PROJECT_NAME} SHARED
            src/dummy.cpp
            src/binary_tree.hpp
            src/iCompressor.hpp
            src/huffman.cpp)

add_executable(run
            src/dummy.cpp
            src/binary_tree.hpp
            src/iCompressor.hpp
            src/huffman.cpp)

target_include_directories(${PROJECT_NAME} PRIVATE src)