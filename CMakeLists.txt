cmake_minimum_required(VERSION 4.5.1)

set(CMAKE_CXX_COMPILER cl.exe)

# Detect vcpkg from PATH
if(NOT CMAKE_TOOLCHAIN_FILE)
    find_program(VCPKG_EXECUTABLE NAMES vcpkg REQUIRED)
    get_filename_component(VCPKG_ROOT "${VCPKG_EXECUTABLE}" DIRECTORY)

    set(CMAKE_TOOLCHAIN_FILE
        "${VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake"
    )
endif()

project(cpp_session LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Global library directories
set(VCPKG_DIR "${VCPKG_INSTALLED_DIR}/${VCPKG_TARGET_TRIPLET}")

include_directories("${VCPKG_DIR}/include")

link_directories(
    "$<IF:$<CONFIG:Debug>,${VCPKG_DIR}/debug/lib,${VCPKG_DIR}/lib>"
)

# Independent source files in codes/
file(GLOB CODE_FILES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/codes/*.cpp"
)

foreach(CODE_FILE IN LISTS CODE_FILES)
    get_filename_component(CODE_NAME "${CODE_FILE}" NAME_WE)

    add_executable(code${CODE_NAME} "${CODE_FILE}")

    set_target_properties(code${CODE_NAME} PROPERTIES
        CXX_SCAN_FOR_MODULES OFF
    )
endforeach()

# Independent projects in mini/
file(GLOB MINI_DIRS CONFIGURE_DEPENDS
    LIST_DIRECTORIES true
    "${CMAKE_CURRENT_SOURCE_DIR}/mini/*"
)

foreach(MINI_DIR IN LISTS MINI_DIRS)
    if(IS_DIRECTORY "${MINI_DIR}")
        get_filename_component(MINI_NAME "${MINI_DIR}" NAME)

        file(GLOB_RECURSE MINI_SOURCES CONFIGURE_DEPENDS
            "${MINI_DIR}/*.cpp"
        )

        file(GLOB_RECURSE MINI_HEADERS CONFIGURE_DEPENDS
            "${MINI_DIR}/*.h"
            "${MINI_DIR}/*.hpp"
        )

        file(GLOB_RECURSE MINI_MODULES CONFIGURE_DEPENDS
            "${MINI_DIR}/*.ixx"
            "${MINI_DIR}/*.cppm"
        )

        add_executable(${MINI_NAME}
            ${MINI_SOURCES}
            ${MINI_HEADERS}
        )

        target_include_directories(${MINI_NAME} PRIVATE
            "${MINI_DIR}"
        )

        if(MINI_MODULES)
            target_sources(${MINI_NAME} PRIVATE
                FILE_SET CXX_MODULES
                FILES ${MINI_MODULES}
            )

            set_target_properties(${MINI_NAME} PROPERTIES
                CXX_SCAN_FOR_MODULES ON
            )
        else()
            set_target_properties(${MINI_NAME} PROPERTIES
                CXX_SCAN_FOR_MODULES OFF
            )
        endif()
    endif()
endforeach()