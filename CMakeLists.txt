cmake_minimum_required(VERSION 3.10.0)
project(GameEngineWithGame VERSION 0.1.0 LANGUAGES C CXX)

message(NOTICE "MAIN PROJECT CMAKE FILE STARTING")

add_definitions(-DUNICODE -D_UNICODE)

# Set the output directory for executables and DLLs
# set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/Debug)

# Add subdirectories
add_subdirectory(GGengine)
add_subdirectory(game)

add_executable(GameEngine WIN32 WinEntry.cpp)

target_link_libraries(GameEngine GGengine)

message(NOTICE "MAIN PROJECT CMAKE FILE FINISHED")
