cmake_minimum_required(VERSION 4.5.1)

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

# C++ standard
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)

# Enable UTF-8 encoding for MSVC
add_compile_options("$<$<COMPILE_LANGUAGE:CXX>:/utf-8>")

# Detect CUDA source files
file(GLOB_RECURSE CUDA_FILES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/codes/*.cu"
    "${CMAKE_CURRENT_SOURCE_DIR}/mini/*.cu"
)

# Enable CUDA only when required
if(CUDA_FILES)
    set(CMAKE_CUDA_STANDARD 20)
    set(CMAKE_CUDA_STANDARD_REQUIRED ON)
    set(CMAKE_CUDA_EXTENSIONS OFF)
    set(CMAKE_CUDA_ARCHITECTURES native)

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

# Independent projects in mini/
file(GLOB MINI_DIRS CONFIGURE_DEPENDS
    LIST_DIRECTORIES true
    "${CMAKE_CURRENT_SOURCE_DIR}/mini/*"
)

foreach(MINI_DIR IN LISTS MINI_DIRS)
    if(NOT IS_DIRECTORY "${MINI_DIR}")
        continue()
    endif()

    get_filename_component(MINI_NAME "${MINI_DIR}" NAME)

    # Source files
    file(GLOB_RECURSE MINI_SOURCES CONFIGURE_DEPENDS
        "${MINI_DIR}/*.cpp"
        "${MINI_DIR}/*.cu"
    )

    # Header files
    file(GLOB_RECURSE MINI_HEADERS CONFIGURE_DEPENDS
        "${MINI_DIR}/*.h"
        "${MINI_DIR}/*.hpp"
        "${MINI_DIR}/*.cuh"
    )

    # C++ module interfaces
    file(GLOB_RECURSE MINI_MODULES CONFIGURE_DEPENDS
        "${MINI_DIR}/*.ixx"
        "${MINI_DIR}/*.cppm"
    )

    # Skip directories without compilable files
    if(NOT MINI_SOURCES AND NOT MINI_MODULES)
        continue()
    endif()

    add_executable(${MINI_NAME}
        ${MINI_SOURCES}
        ${MINI_HEADERS}
    )

    target_include_directories(${MINI_NAME} PRIVATE
        "${MINI_DIR}"
    )

    # CUDA dependencies
    if(MINI_SOURCES MATCHES "\\.cu(;|$)")
        target_link_libraries(${MINI_NAME} PRIVATE CUDA::cudart)
    endif()

    # C++ modules
    if(MINI_MODULES)
        target_sources(${MINI_NAME} PRIVATE
            FILE_SET CXX_MODULES
            FILES ${MINI_MODULES}
        )

        set_target_properties(${MINI_NAME} PROPERTIES
            CXX_SCAN_FOR_MODULES ON
        )
    endif()
endforeach()