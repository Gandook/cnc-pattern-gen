cmake_minimum_required(VERSION 4.1)
project(ClipperPractice)

set(CMAKE_CXX_STANDARD 23)

set(CLIPPER2_UTILS OFF CACHE BOOL "" FORCE)
set(CLIPPER2_EXAMPLES OFF CACHE BOOL "" FORCE)
set(CLIPPER2_TESTS OFF CACHE BOOL "" FORCE)

add_subdirectory(libs/Clipper2_2.0.1/CPP clipper2)

add_executable(ClipperPractice
        main.cpp
        src/Pattern.h
        src/Pattern.cpp
        src/GCode.h
        src/GCode.cpp
)

target_link_libraries(ClipperPractice PRIVATE Clipper2)
