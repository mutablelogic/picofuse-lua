#include "runner.h"
#include <lauxlib.h>
#include <lualib.h>
#include <picofuse/sys.h>

// Runs a Lua script: its chunk is the program, run with what it can use from
// picofuse, and given the arguments after the script's path as "...".
//
//   picofuse-lua script.lua [args...]

// The standard libraries a script gets: not io, os, package or debug, as
// picofuse is the system
#define LIBRARIES (LUA_GLIBK | LUA_COLIBK | LUA_TABLIBK | LUA_STRLIBK | LUA_MATHLIBK | LUA_UTF8LIBK)

///////////////////////////////////////////////////////////////////////////////
// PRIVATE METHODS

// Lua's memory, from picofuse's
static void *_alloc(void *ud, void *ptr, size_t osize, size_t nsize) {
  (void)ud;
  (void)osize;
  if (nsize == 0) {
    sys_free(ptr);
    return NULL;
  }
  return sys_realloc(ptr, nsize);
}

// An error outside a protected call, which Lua can't recover from
static int _panic(lua_State *L) {
  const char *msg = lua_tostring(L, -1);
  sys_printf("picofuse-lua: %s\n", msg != NULL ? msg : "unprotected error");
  return 0;
}

// An error's message, with where it happened
static int _traceback(lua_State *L) {
  const char *msg = lua_tostring(L, 1);
  luaL_traceback(L, L, msg != NULL ? msg : luaL_tolstring(L, 1, NULL), 1);
  return 1;
}

// Calls the function under its nargs arguments on the stack: true when it
// returns, or else its error's written
static bool _call(lua_State *L, int nargs) {
  int base = lua_gettop(L) - nargs;
  lua_pushcfunction(L, _traceback);
  lua_insert(L, base);
  bool ok = lua_pcall(L, nargs, 0, base) == LUA_OK;
  if (!ok) {
    sys_printf("picofuse-lua: %s\n", lua_tostring(L, -1));
    lua_pop(L, 1);
  }
  lua_pop(L, 1);
  return ok;
}

// The state a script runs in: the standard libraries it gets, sys, and print
static lua_State *_state(void) {
  lua_State *L = lua_newstate(_alloc, NULL, luaL_makeseed(NULL));
  if (L == NULL) {
    return NULL;
  }
  lua_atpanic(L, _panic);
  luaL_openselectedlibs(L, LIBRARIES, 0);
  luaL_requiref(L, "sys", runner_open_sys, 1);
  lua_pop(L, 1);
  lua_register(L, "print", runner_print);
  return L;
}

// Runs a script's chunk with its arguments: 0 when it returns
static int _run(lua_State *L, const char *path, int argc, char **argv) {
  if (luaL_loadfile(L, path) != LUA_OK) {
    sys_printf("picofuse-lua: %s\n", lua_tostring(L, -1));
    return 1;
  }
  if (!lua_checkstack(L, argc)) {
    sys_printf("picofuse-lua: too many arguments\n");
    return 1;
  }
  for (int i = 0; i < argc; i++) {
    lua_pushstring(L, argv[i]);
  }
  return _call(L, argc) ? 0 : 1;
}

///////////////////////////////////////////////////////////////////////////////
// MAIN

int main(int argc, char **argv) {
  sys_init(argc, argv, 0, sys_stdio_none);
  if (argc < 2) {
    sys_printf("usage: picofuse-lua script.lua [args...]\n");
    sys_exit();
    return 2;
  }

  int status = 1;
  lua_State *L = _state();
  if (L == NULL) {
    sys_printf("picofuse-lua: can't make a Lua state\n");
  } else {
    status = _run(L, argv[1], argc - 2, argv + 2);
    lua_close(L);
  }

  sys_exit();
  return status;
}
