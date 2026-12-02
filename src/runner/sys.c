#include "runner.h"
#include <lauxlib.h>
#include <picofuse/sys.h>

///////////////////////////////////////////////////////////////////////////////
// PRIVATE METHODS

// sys.puts(str)
static int _sys_puts(lua_State *L) {
  sys_puts(luaL_checkstring(L, 1));
  return 0;
}

static const luaL_Reg _sys[] = {
    {"puts", _sys_puts},
    {NULL, NULL},
};

///////////////////////////////////////////////////////////////////////////////
// PUBLIC METHODS

int runner_open_sys(lua_State *L) {
  luaL_newlib(L, _sys);
  return 1;
}

int runner_print(lua_State *L) {
  int n = lua_gettop(L);
  for (int i = 1; i <= n; i++) {
    if (i > 1) {
      sys_puts("\t");
    }
    sys_puts(luaL_tolstring(L, i, NULL));
    lua_pop(L, 1);
  }
  sys_puts("\n");
  return 0;
}
