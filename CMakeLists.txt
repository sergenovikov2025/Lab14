# Serge Novikov 12/04/2025 Lab 14

cmake_minimum_required(VERSION 3.15)
project(Lab14 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Path to vcpkg
if(NOT DEFINED CMAKE_TOOLCHAIN_FILE)
    set(CMAKE_TOOLCHAIN_FILE "C:/Users/hetze/Downloads/vcpkg-master/vcpkg-master/scripts/buildsystems/vcpkg.cmake" CACHE STRING "")
endif()

# Catch2
find_package(Catch2 CONFIG REQUIRED)

# Add cpp file
add_executable(lab14
    Compression.cpp
)

# Link Catch2 to main
target_link_libraries(lab14 PRIVATE Catch2::Catch2WithMain)