cmake_minimum_required(VERSION 3.22)
project(in-memory-MQ LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Enable compile commands (for IDEs)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Strict warnings
add_compile_options(
    -Wall
    -Wextra
    -Wpedantic
    -Wconversion
)

# Optimization flags for Release
set(CMAKE_CXX_FLAGS_RELEASE "-O3 -march=native -flto -fno-exceptions -fno-rtti")

add_executable(app
src/main.cpp
)

target_include_directories(app PUBLIC include)

