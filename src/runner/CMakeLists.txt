
# The runner
picofuse_executable(
    NAME picofuse-wasm
    LIBRARIES picofuse-sys
    SOURCES main.c natives.c
)
target_link_libraries(picofuse-wasm PRIVATE picofuse-wasm-runtime)
target_compile_options(picofuse-wasm PRIVATE -Wall -Wextra)
install(TARGETS picofuse-wasm DESTINATION bin/${PICOFUSE_TARGET})
