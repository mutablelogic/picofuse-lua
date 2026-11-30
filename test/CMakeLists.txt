# Tests: WebAssembly modules, run by picofuse-wasm on the host, whose output is
# compared with what's expected. Modules in C are built with clang for wasm32 and
# linked with wasm-ld, and in Zig with zig, and each language's tests are skipped
# without its tools. None are built for a board, which can't run them here.
if(CMAKE_CROSSCOMPILING)
    return()
endif()

# Small, for a Pico: the stack, and the memory a module starts with
set(WASM_STACK_SIZE 8192)
set(WASM_INITIAL_MEMORY 65536)

# C: a clang which targets wasm32, and wasm-ld
find_program(WASM_CLANG NAMES clang)
find_program(WASM_LD NAMES wasm-ld)
if(WASM_CLANG)
    execute_process(COMMAND ${WASM_CLANG} -print-targets
        OUTPUT_VARIABLE _wasm_targets ERROR_QUIET)
endif()
if(WASM_CLANG AND WASM_LD AND _wasm_targets MATCHES "wasm32")
    set(WASM_C ON)
else()
    message(STATUS "No clang for wasm32, or no wasm-ld: the C tests are skipped")
endif()

# Zig
find_program(ZIG NAMES zig)
if(NOT ZIG)
    message(STATUS "No zig: the Zig tests are skipped")
endif()

# NAME.wasm from C sources
function(wasm_c_module NAME)
    set(_objects)
    foreach(_source ${ARGN})
        get_filename_component(_base ${_source} NAME_WE)
        set(_object ${CMAKE_CURRENT_BINARY_DIR}/${NAME}/${_base}.o)
        add_custom_command(
            OUTPUT ${_object}
            COMMAND ${CMAKE_COMMAND} -E make_directory ${CMAKE_CURRENT_BINARY_DIR}/${NAME}
            COMMAND ${WASM_CLANG} --target=wasm32 -O2 -nostdlib -Wall -Wextra
                    -I ${PROJECT_SOURCE_DIR}/include
                    -c ${CMAKE_CURRENT_SOURCE_DIR}/${_source} -o ${_object}
            DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/${_source}
                    ${PROJECT_SOURCE_DIR}/include/picofuse-wasm/picofuse.h
            COMMENT "Compiling ${_source} for wasm32")
        list(APPEND _objects ${_object})
    endforeach()
    add_custom_command(
        OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/${NAME}.wasm
        COMMAND ${WASM_LD} --no-entry -z stack-size=${WASM_STACK_SIZE}
                --initial-memory=${WASM_INITIAL_MEMORY}
                -o ${CMAKE_CURRENT_BINARY_DIR}/${NAME}.wasm ${_objects}
        DEPENDS ${_objects}
        COMMENT "Linking ${NAME}.wasm")
    add_custom_target(${NAME}_wasm ALL DEPENDS ${CMAKE_CURRENT_BINARY_DIR}/${NAME}.wasm)
endfunction()

# NAME.wasm from a Zig source, which exports app_started()
function(wasm_zig_module NAME SOURCE)
    add_custom_command(
        OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/${NAME}.wasm
        COMMAND ${ZIG} build-exe ${CMAKE_CURRENT_SOURCE_DIR}/${SOURCE}
                -target wasm32-freestanding -fno-entry -O ReleaseSmall
                --export=app_started --stack ${WASM_STACK_SIZE}
                --initial-memory=${WASM_INITIAL_MEMORY}
                -femit-bin=${CMAKE_CURRENT_BINARY_DIR}/${NAME}.wasm
        WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
        DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/${SOURCE}
        COMMENT "Building ${NAME}.wasm with zig")
    add_custom_target(${NAME}_wasm ALL DEPENDS ${CMAKE_CURRENT_BINARY_DIR}/${NAME}.wasm)
endfunction()

# A test of NAME.wasm: the runner's output, which must be NAME/expected.txt
function(wasm_test NAME)
    add_test(NAME ${NAME}
        COMMAND ${CMAKE_COMMAND}
            -D RUNNER=$<TARGET_FILE:picofuse-wasm>
            -D MODULE=${CMAKE_CURRENT_BINARY_DIR}/${NAME}.wasm
            -D EXPECTED=${CMAKE_CURRENT_SOURCE_DIR}/${NAME}/expected.txt
            -P ${CMAKE_CURRENT_SOURCE_DIR}/compare.cmake)
endfunction()

# In C: app_started() is called, and writes with sys_puts()
if(WASM_C)
    wasm_c_module(runtime_001 runtime_001/app.c)
    wasm_test(runtime_001)
endif()

# The same, in Zig
if(ZIG)
    wasm_zig_module(runtime_002 runtime_002/app.zig)
    wasm_test(runtime_002)
endif()
