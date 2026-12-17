cmake_minimum_required(VERSION 3.10.0)
project(GameEngineWithGame VERSION 0.1.0 LANGUAGES C CXX)

message(NOTICE "MAIN PROJECT CMAKE FILE STARTING")

add_definitions(-DUNICODE -D_UNICODE)

option(BUILD_VULKAN_EXAMPLE "Build the standalone Vulkan triangle example" OFF)
if (BUILD_VULKAN_EXAMPLE)
    add_subdirectory(Examples/VulkanTriangle)
endif()

# Set the output directory for executables and DLLs
# set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/Debug)


# Add subdirectories
add_subdirectory(GGengine)
add_subdirectory(App)

# This
# file(COPY "${CMAKE_SOURCE_DIR}/Assets" DESTINATION "${CMAKE_BINARY_DIR}/Debug")

add_executable(GameEngine WIN32 WinEntry.cpp)

target_link_libraries(GameEngine GGengine App)

# Or this
add_custom_command(TARGET GameEngine POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/External/PardCodeTutorial/Assets"
        "$<TARGET_FILE_DIR:GameEngine>/Assets"
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/Assets"
        "$<TARGET_FILE_DIR:GameEngine>/Assets"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_SOURCE_DIR}/External/PardCodeTutorial/Assets/Meshes/sphere.mtl"
        "$<TARGET_FILE_DIR:GameEngine>/Assets/Meshes/sphere2.mtl"
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_BINARY_DIR}/Debug/Shaders"
        "$<TARGET_FILE_DIR:GameEngine>/Shaders"
    VERBATIM
)

# Suppress warnings for all targets (must be in top level CMakeLists.txt file)
if (MSVC)
    target_compile_options(GameEngine PRIVATE /wd4251 /wd4100)
    target_compile_options(App PRIVATE /wd4251)
    target_compile_options(GGengine PRIVATE /wd4251)
    set(CMAKE_CXX_FLAGS  "${CMAKE_CXX_FLAGS} /W4")
endif()

message(NOTICE "MAIN PROJECT CMAKE FILE FINISHED")
