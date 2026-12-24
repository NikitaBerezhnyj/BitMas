cmake_minimum_required(VERSION 3.10)
project(BitMas VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(bitmas src/main.cpp src/screen.cpp src/snow.cpp src/terminal.cpp src/tree.cpp)

# The generator expression stops Visual Studio from adding a Debug/Release subfolder.
set_target_properties(bitmas PROPERTIES RUNTIME_OUTPUT_DIRECTORY "$<1:${CMAKE_BINARY_DIR}>")

if(MINGW)
    set_target_properties(bitmas PROPERTIES LINK_FLAGS "-static")
endif()
