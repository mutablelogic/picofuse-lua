set(WAMR_ROOT_DIR ${CMAKE_CURRENT_LIST_DIR}/../third_party/wasm-micro-runtime)

# The interpreter only, and nothing the guest gets except our imports
set(WAMR_BUILD_INTERP 1)
set(WAMR_BUILD_FAST_INTERP 1)
set(WAMR_BUILD_AOT 0)
set(WAMR_BUILD_JIT 0)
set(WAMR_BUILD_LIBC_BUILTIN 0)
set(WAMR_BUILD_LIBC_WASI 0)
set(WAMR_BUILD_MULTI_MODULE 0)

if(CMAKE_CROSSCOMPILING)
    set(WAMR_BUILD_PLATFORM picofuse)  # PR 5
    set(WAMR_BUILD_TARGET THUMB)       # check build-scripts for the M33 name
elseif(APPLE)
    set(WAMR_BUILD_PLATFORM darwin)
    set(WAMR_BUILD_TARGET AARCH64)
else()
    set(WAMR_BUILD_PLATFORM linux)
    set(WAMR_BUILD_TARGET ${CMAKE_SYSTEM_PROCESSOR})  # x86_64 or aarch64, uppercased
endif()

include(${WAMR_ROOT_DIR}/build-scripts/runtime_lib.cmake)
add_library(picofuse-wasm-runtime STATIC ${WAMR_RUNTIME_LIB_SOURCE})
