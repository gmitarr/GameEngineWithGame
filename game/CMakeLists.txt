cmake_minimum_required(VERSION 3.5.0)
project(game VERSION 0.1.0 LANGUAGES C CXX)

add_definitions(-DUNICODE -D_UNICODE)

# Create GGengineApp as an executable
add_executable(game
    WinEntry.cpp
)

# Include directories for header files
target_include_directories(game PRIVATE
    ${CMAKE_SOURCE_DIR}/../GGengine/Window
    ${CMAKE_SOURCE_DIR}/../GGengine/pch
    ${CMAKE_SOURCE_DIR}/../GGengine/Graphics/src
    ${CMAKE_SOURCE_DIR}/../GGengine/Graphics/inc
)

# Link the executable with the GGengine library
target_link_libraries(game GGengine)