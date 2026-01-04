cmake_minimum_required(VERSION 3.20)

project(JetStream VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Compiler-specific flags for performance and strictness
if(MSVC)
    add_compile_options(/W4 /WX) # Warning level 4 and treat warnings as errors
else()
    add_compile_options(-Wall -Wextra -Wpedantic -Werror -O3 -march=native)
endif()


set(SOURCES
    src/main.cpp
)

include_directories(include)
add_executable(${PROJECT_NAME} ${SOURCES})

message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "Compiler: ${CMAKE_CXX_COMPILER_ID}")
