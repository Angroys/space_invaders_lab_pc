cmake_minimum_required(VERSION 3.16)
project(space_invaders C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

find_package(raylib REQUIRED)

file(GLOB SOURCES CONFIGURE_DEPENDS src/*.c)
add_executable(space_invaders ${SOURCES})

target_include_directories(space_invaders PRIVATE src)
target_compile_options(space_invaders PRIVATE -Wall -Wextra)
target_link_libraries(space_invaders PRIVATE raylib)