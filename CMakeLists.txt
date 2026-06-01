cmake_minimum_required(VERSION 3.1)
project(Chess)

set(CMAKE_CXX_STANDARD 17)

add_subdirectory(lib/raylib)

add_executable(Chess src/main.cpp
        src/ChessHandler.cpp
        src/ChessHandler.h
        src/UCIEngine.cpp
        src/UCIEngine.h
)

target_link_libraries(Chess PUBLIC raylib)

target_include_directories(Chess PUBLIC
    lib/chessLib/include
)