#include "runner.h"
#include <lauxlib.h>
#include <lualib.h>
#include <picofuse/sys.h>

// Runs a Lua script: it's loaded and run, with what it can use from picofuse,
// and then its app_started() is called, if it defines one.
//
//   picofuse-lua script.lua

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

// Calls what's on the top of the stack with no arguments: true when it returns,
// or else its error's written
static bool _call(lua_State *L, const char *what) {
  lua_pushcfunction(L, _traceback);
  lua_insert(L, -2);
  bool ok = lua_pcall(L, 0, 0, -2) == LUA_OK;
  if (!ok) {
    sys_printf("picofuse-lua: %s: %s\n", what, lua_tostring(L, -1));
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

// Runs a script, and its app_started(): 0 when they both return
static int _run(lua_State *L, const char *path) {
  if (luaL_loadfile(L, path) != LUA_OK) {
    sys_printf("picofuse-lua: %s\n", lua_tostring(L, -1));
    return 1;
  }
  if (!_call(L, path)) {
    return 1;
  }
  if (lua_getglobal(L, "app_started") == LUA_TNIL) {
    lua_pop(L, 1);
    return 0;
  }
  return _call(L, "app_started()") ? 0 : 1;
}

///////////////////////////////////////////////////////////////////////////////
// MAIN

int main(int argc, char **argv) {
  sys_init(argc, argv, 0, sys_stdio_none);
  if (argc != 2) {
    sys_printf("usage: picofuse-lua script.lua\n");
    sys_exit();
    return 2;
  }

  int status = 1;
  lua_State *L = _state();
  if (L == NULL) {
    sys_printf("picofuse-lua: can't make a Lua state\n");
  } else {
    status = _run(L, argv[1]);
    lua_close(L);
  }

  sys_exit();
  return status;
}
