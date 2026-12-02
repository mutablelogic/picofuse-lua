cmake_minimum_required(VERSION 3.20)

# Where picofuse is installed (its `make install PREFIX=...`)
set(PICOFUSE_PREFIX "/opt/picofuse" CACHE PATH "Prefix of the picofuse installation")

# The board to build for (e.g. pico2_w), or else the host is built for
set(PICO_BOARD "" CACHE STRING "Pico board")

# Cross-compile for a board with the Arm GNU toolchain, which compiled picofuse.
# This has to happen before project(), which checks that the compiler works.
if(PICO_BOARD)
    set(CMAKE_SYSTEM_NAME Generic)
    set(CMAKE_SYSTEM_PROCESSOR arm)
    set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
    if(NOT CMAKE_C_COMPILER)
        find_program(CMAKE_C_COMPILER arm-none-eabi-gcc REQUIRED)
    endif()
endif()

project(picofuse-lua C)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

# picofuse installation
set(_picofuse "${PICOFUSE_PREFIX}/cmake/picofuse_executable.cmake")
if(NOT EXISTS "${_picofuse}")
    message(FATAL_ERROR "picofuse isn't installed in ${PICOFUSE_PREFIX}: set PICOFUSE_PREFIX")
endif()
include("${_picofuse}")
if(NOT PICOFUSE_TARGET)
    message(FATAL_ERROR "picofuse in ${PICOFUSE_PREFIX} is an older installation, "
        "without lib/<target>: run make install in picofuse again")
endif()
find_package(PkgConfig REQUIRED)
pkg_check_modules(PICOFUSE_SYS REQUIRED IMPORTED_TARGET picofuse-sys)

# Lua: builds the picofuse-lua-runtime library
include(${CMAKE_CURRENT_LIST_DIR}/cmake/lua.cmake)

# Lua's licence is at the end of its lua.h, which NOTICE.md reproduces
install(FILES ${CMAKE_CURRENT_LIST_DIR}/NOTICE.md DESTINATION share/licenses/picofuse-lua)

# Runner
add_subdirectory(src/runner)

# Tests
include(CTest)
add_subdirectory(test)
