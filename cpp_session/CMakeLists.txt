cmake_minimum_required(VERSION 4.5.1)

# Use clang-cl (must be set before project())
if(NOT CMAKE_CXX_COMPILER)
    find_program(CLANG_CL_EXECUTABLE NAMES clang-cl REQUIRED)
    set(CMAKE_C_COMPILER   "${CLANG_CL_EXECUTABLE}")
    set(CMAKE_CXX_COMPILER "${CLANG_CL_EXECUTABLE}")
endif()

# Detect vcpkg from PATH
if(NOT CMAKE_TOOLCHAIN_FILE)
    find_program(VCPKG_EXECUTABLE NAMES vcpkg REQUIRED)
    get_filename_component(VCPKG_ROOT "${VCPKG_EXECUTABLE}" DIRECTORY)

    set(CMAKE_TOOLCHAIN_FILE
        "${VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake"
    )
endif()

project(cpp_session LANGUAGES CXX)

# Project root for shared data files
add_compile_definitions(PROJECT_ROOT="${CMAKE_CURRENT_SOURCE_DIR}")

# Standards per language:
#   .cpp -> C++23 (clang-cl)
#   .cu  -> C++20 (nvcc; C++23 is often problematic with nvcc)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)

set(CMAKE_CUDA_STANDARD 20)
set(CMAKE_CUDA_STANDARD_REQUIRED ON)
set(CMAKE_CUDA_EXTENSIONS OFF)

# Enable UTF-8 encoding (clang-cl accepts MSVC-style flags)
add_compile_options("$<$<COMPILE_LANGUAGE:CXX>:/utf-8>")

# Detect CUDA source files
file(GLOB_RECURSE CUDA_FILES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/codes/*.cu"
    "${CMAKE_CURRENT_SOURCE_DIR}/mini/*.cu"
    "${CMAKE_CURRENT_SOURCE_DIR}/practice/*.cu"
)

# Enable CUDA only when required
# Note: nvcc on Windows only supports cl.exe as host compiler,
# so .cu files go through nvcc + MSVC, while .cpp files use clang-cl.
if(CUDA_FILES)
    set(CMAKE_CUDA_ARCHITECTURES native)

    # Force nvcc to use MSVC cl.exe as host compiler (not clang-cl)
    if(NOT CMAKE_CUDA_HOST_COMPILER)
        find_program(MSVC_CL_EXECUTABLE NAMES cl REQUIRED)
        set(CMAKE_CUDA_HOST_COMPILER "${MSVC_CL_EXECUTABLE}")
    endif()

    # nvcc passes these to cl.exe; CCCL (thrust/cub) requires the conforming preprocessor
    add_compile_options(
        "$<$<COMPILE_LANGUAGE:CUDA>:-Xcompiler=/utf-8>"
        "$<$<COMPILE_LANGUAGE:CUDA>:-Xcompiler=/Zc:preprocessor>"
    )

    enable_language(CUDA)
    find_package(CUDAToolkit REQUIRED)
endif()

# Global vcpkg library directories
set(VCPKG_DIR "${VCPKG_INSTALLED_DIR}/${VCPKG_TARGET_TRIPLET}")

include_directories("${VCPKG_DIR}/include")

# Discover installed libraries
file(GLOB VCPKG_DEBUG_LIBS CONFIGURE_DEPENDS
    "${VCPKG_DIR}/debug/lib/*.lib"
)

file(GLOB VCPKG_RELEASE_LIBS CONFIGURE_DEPENDS
    "${VCPKG_DIR}/lib/*.lib"
)

# Link libraries according to build configuration
foreach(LIB IN LISTS VCPKG_DEBUG_LIBS)
    link_libraries(debug "${LIB}")
endforeach()

foreach(LIB IN LISTS VCPKG_RELEASE_LIBS)
    link_libraries(optimized "${LIB}")
endforeach()

# Independent source files in codes/
file(GLOB_RECURSE CODE_FILES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/codes/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/codes/*.cu"
)

foreach(CODE_FILE IN LISTS CODE_FILES)
    file(RELATIVE_PATH CODE_NAME
        "${CMAKE_CURRENT_SOURCE_DIR}/codes"
        "${CODE_FILE}"
    )

    string(REGEX REPLACE "\\.[^.]+$" "" CODE_NAME "${CODE_NAME}")
    string(REPLACE "/" "_" CODE_NAME "${CODE_NAME}")

    add_executable(${CODE_NAME} "${CODE_FILE}")

    if(CODE_FILE MATCHES "\\.cu$")
        target_link_libraries(${CODE_NAME} PRIVATE CUDA::cudart)
    endif()
endforeach()

# Independent projects: one subfolder = one executable
function(add_project_dirs ROOT_NAME)
    file(GLOB PROJECT_DIRS CONFIGURE_DEPENDS
        LIST_DIRECTORIES true
        "${CMAKE_CURRENT_SOURCE_DIR}/${ROOT_NAME}/*"
    )

    foreach(PROJECT_DIR IN LISTS PROJECT_DIRS)
        if(NOT IS_DIRECTORY "${PROJECT_DIR}")
            continue()
        endif()

        get_filename_component(PROJECT_NAME_ "${PROJECT_DIR}" NAME)

        # Source files
        file(GLOB_RECURSE PROJECT_SOURCES CONFIGURE_DEPENDS
            "${PROJECT_DIR}/*.cpp"
            "${PROJECT_DIR}/*.cu"
        )

        # Header files
        file(GLOB_RECURSE PROJECT_HEADERS CONFIGURE_DEPENDS
            "${PROJECT_DIR}/*.h"
            "${PROJECT_DIR}/*.hpp"
            "${PROJECT_DIR}/*.cuh"
        )

        # Skip directories without compilable files
        if(NOT PROJECT_SOURCES)
            continue()
        endif()

        add_executable(${PROJECT_NAME_}
            ${PROJECT_SOURCES}
            ${PROJECT_HEADERS}
        )

        set(PROJECT_INCLUDE_DIRS "${PROJECT_DIR}")
        foreach(PROJECT_HEADER IN LISTS PROJECT_HEADERS)
            get_filename_component(HEADER_DIR "${PROJECT_HEADER}" DIRECTORY)
            list(APPEND PROJECT_INCLUDE_DIRS "${HEADER_DIR}")
        endforeach()
        list(REMOVE_DUPLICATES PROJECT_INCLUDE_DIRS)

        target_include_directories(${PROJECT_NAME_} PRIVATE ${PROJECT_INCLUDE_DIRS})

        # CUDA dependencies
        if(PROJECT_SOURCES MATCHES "\\.cu(;|$)")
            target_link_libraries(${PROJECT_NAME_} PRIVATE CUDA::cudart)
        endif()
    endforeach()
endfunction()

add_project_dirs(mini)
add_project_dirs(practice)
