# Tests: Lua scripts, run by picofuse-lua on the host, whose output, and exit
# status, are compared with what's expected. None are run for a board.
if(CMAKE_CROSSCOMPILING)
    return()
endif()

# A test of NAME/app.lua, run from here so errors name it as that: the runner's
# output, which must be NAME/expected.txt,
# and its exit status, 0 unless another's given, with any ARGS after its path
function(lua_test NAME)
    cmake_parse_arguments(ARG "" "STATUS" "ARGS" ${ARGN})
    if(NOT DEFINED ARG_STATUS)
        set(ARG_STATUS 0)
    endif()
    add_test(NAME ${NAME}
        COMMAND ${CMAKE_COMMAND}
            -D RUNNER=$<TARGET_FILE:picofuse-lua>
            -D DIR=${CMAKE_CURRENT_SOURCE_DIR}
            -D SCRIPT=${NAME}/app.lua
            -D EXPECTED=${CMAKE_CURRENT_SOURCE_DIR}/${NAME}/expected.txt
            -D STATUS=${ARG_STATUS}
            "-D ARGS=${ARG_ARGS}"
            -P ${CMAKE_CURRENT_SOURCE_DIR}/compare.cmake)
endfunction()

# sys.puts(), and the arguments after the script's path as "..."
lua_test(runtime_001 ARGS one "two words")

# The standard libraries it gets, and print(), and the ones it doesn't
lua_test(runtime_002)

# An error, with where it happened, and an exit status of 1
lua_test(runtime_003 STATUS 1)
