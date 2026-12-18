cmake_minimum_required(VERSION 3.10.0)
project(GGengine VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_definitions(-DUNICODE -D_UNICODE)

## Create GGengine as a shared library
# These are our .dll files
add_library(GGengine SHARED
    Window/Window.cpp
    SourceFiles/Camera/Camera.cpp
    SourceFiles/Collision/Collision.cpp
    SourceFiles/Collision/ColliderOutline.cpp
    SourceFiles/Fog/Fog.cpp
    SourceFiles/Rain/Rain.cpp
    Graphics/src/Graphics.cpp
    Graphics/src/Exercises/DrawTestCube.cpp
    Graphics/src/Exercises/DrawTestHexagon.cpp
    Graphics/src/Exercises/DrawTestTriangle.cpp
    SourceFiles/Bindable/Topology.cpp
    SourceFiles/Bindable/TransformCbuf.cpp
    SourceFiles/Bindable/ConstantBuffer.cpp
    SourceFiles/Bindable/VertexBuffer.cpp
    SourceFiles/Bindable/IndexBuffer.cpp
    SourceFiles/Bindable/InputLayout.cpp
    SourceFiles/Bindable/PixelShader.cpp
    SourceFiles/Bindable/VertexShader.cpp
    SourceFiles/Bindable/Texture.cpp
    SourceFiles/Bindable/RasterizerState.cpp
    SourceFiles/Drawable/IDrawable.cpp
    SourceFiles/Drawable/Box/Box.cpp
    SourceFiles/Drawable/Hypercraft/Hypercraft.cpp
    SourceFiles/Drawable/Mesh/Mesh.cpp
    SourceFiles/Drawable/Plane/Plane.cpp
)



## INCLUDE PATHS
message(NOTICE "Including directories")
# Include directories for header files
target_include_directories(GGengine PUBLIC
    Window
    HeaderFiles/Camera
    HeaderFiles/Collision
    HeaderFiles/Fog
    HeaderFiles/Rain
    pch
    Graphics/inc
    ErrorHandler
    HeaderFiles/Bindable
    HeaderFiles/Drawable
    HeaderFiles/Drawable/Box
    HeaderFiles/Drawable/Hypercraft
    HeaderFiles/Drawable/Mesh
    HeaderFiles/Drawable/Plane
)

# Link Direct3D 11, Direct3D Compiler, and DirectX Error libraries
target_link_libraries(GGengine d3d11 d3dcompiler windowscodecs)

# Define DLL-specific macros for Windows in the library
target_compile_definitions(GGengine PRIVATE BUILD_DLL)

## SHADERS BEGIN
message(NOTICE "Configuring Shaders")
# Set the shader source and output directory path variables
set(SHADER_SRC_DIR "${CMAKE_SOURCE_DIR}/GGengine/Graphics/Shaders")
# Create Shader Folder in build directory
set(SHADER_BIN_DIR "${CMAKE_BINARY_DIR}/Debug/Shaders")
# Create the output directory if it doesn't exist
file(MAKE_DIRECTORY ${SHADER_BIN_DIR})

# Use the fxc.exe shipped with the repository.
set(FXC_PATH "${CMAKE_SOURCE_DIR}/fxc.exe")

# List of shaders to compile
set(SHADERS
    VertexShader.hlsl
    PixelShader.hlsl
    VertexShaderTriangle.hlsl
    PixelShaderTriangle.hlsl
    VertexShader_HYPERCRAFT.hlsl
    PixelShader_HYPERCRAFT.hlsl
    MeshVertexShader.hlsl
    MeshPixelShader.hlsl
    MeshWireframePixelShader.hlsl
    MeshUntexturedPixelShader.hlsl
    PlanePixelShader.hlsl
    RainVertexShader.hlsl
    RainPixelShader.hlsl
)

# Compile each shader
foreach(SHADER ${SHADERS})
    get_filename_component(SHADER_NAME ${SHADER} NAME_WE)
    if(${SHADER_NAME} MATCHES "VertexShader")
        set(SHADER_MODEL "vs_5_0")
    elseif(${SHADER_NAME} MATCHES "PixelShader")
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

message(NOTICE "Finished Configuring Shaders")

# Add a custom target to build the shaders
add_custom_target(Shaders ALL DEPENDS ${SHADER_OUTPUTS})

# Ensure shaders are built before the main target
add_dependencies(${PROJECT_NAME} Shaders)

## SHADERS END
