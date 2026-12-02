# The runner
picofuse_executable(
    NAME picofuse-lua
    LIBRARIES picofuse-sys
    SOURCES main.c sys.c
)
target_link_libraries(picofuse-lua PRIVATE picofuse-lua-runtime)
target_compile_options(picofuse-lua PRIVATE -Wall -Wextra)
install(TARGETS picofuse-lua DESTINATION bin/${PICOFUSE_TARGET})
