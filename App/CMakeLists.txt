cmake_minimum_required(VERSION 3.10.0)
project(App VERSION 0.1.0 LANGUAGES C CXX)

add_definitions(-DUNICODE -D_UNICODE)



add_library(App SHARED

    game/App.cpp
    game/GameMenu.cpp
    game/SettingsHandler.cpp
)

target_include_directories(App PUBLIC

    game
)


## Instead this below, use target_link_libraries to link to GGengine
# include_directories( ${CMAKE_SOURCE_DIR}

#     /GGengine/HeaderFiles
# )

# Link Direct3D 11, Direct3D Compiler, and DirectX Error libraries
target_link_libraries(App GGengine d3d11 d3dcompiler)

# Define DLL-specific macros for Windows in the library
target_compile_definitions(App PRIVATE BUILD_APP_DLL)