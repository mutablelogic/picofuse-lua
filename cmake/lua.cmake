set(LUA_ROOT_DIR ${CMAKE_CURRENT_LIST_DIR}/../third_party/lua)

# Lua's core and its libraries: every source but its own interpreter (lua.c),
# the amalgamation (onelua.c), and its tests (ltests.c)
file(GLOB LUA_SOURCES ${LUA_ROOT_DIR}/l*.c)
list(REMOVE_ITEM LUA_SOURCES
    ${LUA_ROOT_DIR}/lua.c
    ${LUA_ROOT_DIR}/ltests.c)

add_library(picofuse-lua-runtime STATIC ${LUA_SOURCES})
target_include_directories(picofuse-lua-runtime PUBLIC ${LUA_ROOT_DIR})
set_target_properties(picofuse-lua-runtime PROPERTIES C_STANDARD 99)

# On a host, POSIX for the libraries the runner doesn't open (mkstemp rather
# than tmpnam); on a board, plain C
if(NOT CMAKE_CROSSCOMPILING)
    target_compile_definitions(picofuse-lua-runtime PRIVATE LUA_USE_POSIX)
endif()
if(NOT APPLE AND NOT CMAKE_CROSSCOMPILING)
    target_link_libraries(picofuse-lua-runtime PUBLIC m)
endif()
