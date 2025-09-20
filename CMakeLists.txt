cmake_minimum_required(VERSION 3.20)
project(UserServiceDemo CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ---- GoogleTest + GoogleMock con FetchContent ----
include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(googletest)

enable_testing()

# ---- Ejecutable de tests ----
add_executable(UserServiceTests
  tests/UserServiceTest.cpp
)

# Incluye tus headers de dominio
target_include_directories(UserServiceTests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)

# Enlaza gtest/gmock
target_link_libraries(UserServiceTests
  PRIVATE
    gtest
    gmock
    gtest_main
)

include(GoogleTest)
gtest_discover_tests(UserServiceTests)

