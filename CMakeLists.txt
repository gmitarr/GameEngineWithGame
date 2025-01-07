cmake_minimum_required(VERSION 3.5.0)
project(GameEngineWithGame VERSION 0.1.0 LANGUAGES C CXX)

add_definitions(-DUNICODE -D_UNICODE)

# Add subdirectories
add_subdirectory(GGengine)
add_subdirectory(game)