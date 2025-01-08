cmake_minimum_required(VERSION 3.10.0)
project(GGengine VERSION 0.1.0 LANGUAGES C CXX)

add_definitions(-DUNICODE -D_UNICODE)

# Create GGengine as a shared library
add_library(GGengine SHARED

    Window/Window.cpp
    Graphics/src/Graphics.cpp
)

# Include directories for header files
target_include_directories(GGengine PUBLIC
    ${CMAKE_SOURCE_DIR}/GGengine/Window
    ${CMAKE_SOURCE_DIR}/GGengine/pch
    ${CMAKE_SOURCE_DIR}/GGengine/Graphics/src
    ${CMAKE_SOURCE_DIR}/GGengine/Graphics/inc
)

# Link Direct3D 11 and Direct3D Compiler libraries
target_link_libraries(GGengine d3d11 d3dcompiler)

# Define DLL-specific macros for Windows in the library
target_compile_definitions(GGengine PRIVATE BUILD_DLL)


# ## IMPORTANT
# # Set the output directory for DLL files to be the same as the executable
set_target_properties(GGengine PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})


