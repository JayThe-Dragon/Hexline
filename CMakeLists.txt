cmake_minimum_required(VERSION 3.23)

project(HexLine)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(HexLine)

target_include_directories(HexLine PUBLIC "Patterns/")
target_include_directories(HexLine PUBLIC "Classes/")
target_include_directories(HexLine PUBLIC "Scripts/Include")

file(READ "${CMAKE_CURRENT_SOURCE_DIR}/Ascii/hexxy.txt" ASCII_ART_CONTENT)
configure_file(
  "${CMAKE_CURRENT_SOURCE_DIR}/Scripts/Include/ascii_art.h.in"
  "${CMAKE_CURRENT_BINARY_DIR}/generated/ascii_art.h"
  @ONLY
)

target_include_directories(HexLine PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/generated")

target_sources(HexLine
  PRIVATE
    Scripts/main.cpp
    Scripts/Include/helper.cpp
    Classes/HCS.cpp
    Patterns/hexPatterns.cpp
)


