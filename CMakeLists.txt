cmake_minimum_required(VERSION 4.5.1)

# Compiler and project-local vcpkg toolchain.
set(CMAKE_CXX_COMPILER clang-cl)

set(CMAKE_TOOLCHAIN_FILE "C:/vcpkg/scripts/buildsystems/vcpkg.cmake")
set(VCPKG_INSTALLED_DIR "${CMAKE_CURRENT_SOURCE_DIR}/vcpkg_installed")
set(VCPKG_TARGET_TRIPLET "x64-windows")

project(thermal_engine LANGUAGES CXX)

# Python interpreter and native extension dependencies.
set(PYBIND11_FINDPYTHON ON)

find_package(
    Python REQUIRED
    COMPONENTS Interpreter Development.Module
)

find_package(pybind11 CONFIG REQUIRED)

# Build the importable C++ extension.
pybind11_add_module(
    thermal_engine
    server/engine/bindings.cpp
    server/engine/solver.cpp
)

target_compile_features(
    thermal_engine PRIVATE cxx_std_23
)

install(
    TARGETS thermal_engine
    LIBRARY DESTINATION .
    RUNTIME DESTINATION .
)