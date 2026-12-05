# Top-level build file. CMake reads this to learn what to build and how.
cmake_minimum_required(VERSION 3.20)
project(MiniRedis LANGUAGES CXX)

# Use modern C++ and fail loudly if the compiler can't do it.
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)   # lets editors/clangd understand the code

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Debug)
endif()

# Warnings are free bug reports. Treat the common ones as errors.
add_compile_options(-Wall -Wextra -Wpedantic -Werror)

# Optional: build with AddressSanitizer + UBSan to catch memory bugs.
option(MINIREDIS_SANITIZE "Build with ASan and UBSan" OFF)
if(MINIREDIS_SANITIZE)
  add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer)
  add_link_options(-fsanitize=address,undefined)
endif()

# All server logic lives in a library so both the binary and the tests use it.
add_library(miniredis_core
  src/server.cpp
)
target_include_directories(miniredis_core PUBLIC src)

# The actual server executable: a tiny main() that calls into the library.
add_executable(miniredis src/main.cpp)
target_link_libraries(miniredis PRIVATE miniredis_core)

# Tests (GoogleTest is downloaded at configure time, see tests/CMakeLists.txt).
option(MINIREDIS_BUILD_TESTS "Build unit tests" ON)
if(MINIREDIS_BUILD_TESTS)
  enable_testing()
  add_subdirectory(tests)
endif()
