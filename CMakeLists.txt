cmake_minimum_required(VERSION 3.28)

project(scratchpad VERSION 1.0.0 LANGUAGES CXX)

# Default to C++23 (override with -DCMAKE_CXX_STANDARD=20 if needed)
set(CMAKE_CXX_STANDARD 23 CACHE STRING "C++ standard (20 or 23)")
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_SCAN_FOR_MODULES ON)

add_executable(${PROJECT_NAME}
    src/main.cpp
    src/set_7.cpp
    src/set_8.cpp
)

target_compile_options(${PROJECT_NAME} PRIVATE
    -Wall
    -Wextra
    -Wconversion
    -Wshadow
    -Wpedantic
)

# block needs to go after add_executable(...)
# because PROJECT NAME comes before.
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    target_compile_options(${PROJECT_NAME} PRIVATE -fsanitize=address,undefined -fno-omit-frame-pointer)
    target_link_options(${PROJECT_NAME} PRIVATE -fsanitize=address,undefined)
endif()