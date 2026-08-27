cmake_minimum_required(VERSION 3.14)
project(chess-engine)

set(RAYLIB_VERSION 5.5)
set(RAYLIB_CPP_VERSION v5.5.0)

# raylib
find_package(raylib QUIET)
if (NOT raylib_FOUND)
    include(FetchContent)
    FetchContent_Declare(
        raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_TAG ${RAYLIB_VERSION}
        GIT_SHALLOW 1
    )
    FetchContent_MakeAvailable(raylib)
endif()

# raylib-cpp
find_package(raylib_cpp QUIET)
if (NOT raylib_cpp_FOUND)
    include(FetchContent)
    FetchContent_Declare(
        raylib_cpp
        GIT_REPOSITORY https://github.com/RobLoach/raylib-cpp.git
        GIT_TAG ${RAYLIB_CPP_VERSION}
    )
    FetchContent_MakeAvailable(raylib_cpp)
endif()

add_executable(${PROJECT_NAME} 
    src/gui/main.cpp 
    src/gui/chessboard.cpp
    src/gui/textures.cpp
    src/engine/uci.cpp
    src/engine/chessgame.cpp
)

target_include_directories(${PROJECT_NAME} 
    PRIVATE src/gui 
    PRIVATE src/common
    PRIVATE src/engine
)

set_target_properties(${PROJECT_NAME} PROPERTIES CXX_STANDARD 20)
target_link_libraries(${PROJECT_NAME} PUBLIC raylib raylib_cpp)
