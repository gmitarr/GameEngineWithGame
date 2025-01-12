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
    # DirectXMath paths. Doesnt work sadly
    "C:/Program Files (x86)/Windows Kits/10/Include/10.0.26100.0/um"
    "C:/Program Files (x86)/Windows Kits/10/Include/10.0.26100.0/shared"
    "C:/Program Files (x86)/Windows Kits/10/Include/10.0.26100.0/winrt"
    # "C:/Program Files (x86)/Windows Kits/10/Include/10.0.26100.0/cppwinrt"
)


# Link Direct3D 11, Direct3D Compiler, and DirectX Error libraries
target_link_libraries(GGengine d3d11 d3dcompiler)


# Define DLL-specific macros for Windows in the library
target_compile_definitions(GGengine PRIVATE BUILD_DLL)

# Set the output directory for DLL files to be the same as the executable
set_target_properties(GGengine PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

# Set the shader source and output directory path variables
set(SHADER_SRC_DIR "${CMAKE_SOURCE_DIR}/GGengine/Graphics/Shaders")
# Create Shader Folder in build directory
set(SHADER_BIN_DIR "${CMAKE_BINARY_DIR}/GGengine/Shaders")

# Create the output directory if it doesn't exist
file(MAKE_DIRECTORY ${SHADER_BIN_DIR})

# Path to fxc.exe (update this path if necessary)
set(FXC_PATH "C:/Program Files (x86)/Windows Kits/10/bin/10.0.22000.0/x64/fxc.exe")

# List of shaders to compile
set(SHADERS
    VertexShader.hlsl
    PixelShader.hlsl
)

# Compile each shader
foreach(SHADER ${SHADERS})
    get_filename_component(SHADER_NAME ${SHADER} NAME_WE)
    if(${SHADER_NAME} STREQUAL "VertexShader")
        set(SHADER_MODEL "vs_5_0")
    elseif(${SHADER_NAME} STREQUAL "PixelShader")
        set(SHADER_MODEL "ps_5_0")
    endif()
    add_custom_command(
        OUTPUT ${SHADER_BIN_DIR}/${SHADER_NAME}.cso
        COMMAND ${FXC_PATH} /T ${SHADER_MODEL} /Fo ${SHADER_BIN_DIR}/${SHADER_NAME}.cso ${SHADER_SRC_DIR}/${SHADER}
        DEPENDS ${SHADER_SRC_DIR}/${SHADER}
        COMMENT "Compiling ${SHADER}"
        VERBATIM
    )
    list(APPEND SHADER_OUTPUTS ${SHADER_BIN_DIR}/${SHADER_NAME}.cso)
endforeach()

# Add a custom target to build the shaders
add_custom_target(Shaders ALL DEPENDS ${SHADER_OUTPUTS})

# Ensure shaders are built before the main target
add_dependencies(${PROJECT_NAME} Shaders)




