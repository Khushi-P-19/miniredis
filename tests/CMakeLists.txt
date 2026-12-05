# Download GoogleTest at configure time, pinned to a release tag,
# so every machine (yours, CI) builds against the exact same version.
include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG        v1.17.0
  GIT_SHALLOW    TRUE
)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(miniredis_tests
  test_server.cpp
)
target_link_libraries(miniredis_tests PRIVATE miniredis_core GTest::gtest_main)

# Register each TEST() with CTest so `ctest` can run and report them.
include(GoogleTest)
gtest_discover_tests(miniredis_tests)
