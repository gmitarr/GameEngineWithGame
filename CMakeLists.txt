cmake_minimum_required(VERSION 3.10.0)
project(GameEngineWithGame VERSION 0.1.0 LANGUAGES C CXX)

add_definitions(-DUNICODE -D_UNICODE)

# Add subdirectories
add_subdirectory(GGengine)
# add_subdirectory(game)

add_executable(GameEngine WinEntry.cpp)

target_link_libraries(GameEngine GGengine)

# Ensure the output directory for executables is set
set_target_properties(GameEngine PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

# Set the subsystem to Windows for the GameEngine target
set_target_properties(GameEngine PROPERTIES LINK_FLAGS "/SUBSYSTEM:WINDOWS")