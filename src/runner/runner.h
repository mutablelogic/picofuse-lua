#pragma once
#include <lua.h>

// What a script can use from picofuse, which the runner opens

// The "sys" table: sys.puts(str), which writes a string without a newline
int runner_open_sys(lua_State *L);

// print(...), as Lua's, but written with sys_puts()
int runner_print(lua_State *L);
