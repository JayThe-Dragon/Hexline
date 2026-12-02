cmake_minimum_required(VERSION 3.23)

project(HexLine)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(HexLine)

target_include_directories(HexLine PUBLIC "Patterns/")
target_include_directories(HexLine PUBLIC "Classes/")
target_include_directories(HexLine PUBLIC "Scripts/Include")


target_sources(HexLine
  PRIVATE
    Scripts/main.cpp
    Scripts/Include/helper.cpp
    Classes/HCS.cpp
    Patterns/hexPatterns.cpp
)


