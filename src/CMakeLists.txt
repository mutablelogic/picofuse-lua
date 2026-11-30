
# The runner
picofuse_executable(
    NAME picofuse-wasm
    LIBRARIES picofuse-sys
    SOURCES src/runner/main.c
)
target_link_libraries(picofuse-wasm PRIVATE picofuse-wasm-runtime)
target_compile_options(picofuse-wasm PRIVATE -Wall -Wextra)
