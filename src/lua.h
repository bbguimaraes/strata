#ifndef STRATA_LUA_H
#define STRATA_LUA_H

#include <stdbool.h>

typedef struct lua_State lua_State;

/** A message handler which logs a stack trace and the error message. */
int lua_msgh(lua_State *L);

/** Executes the Lua code in \p src with \ref lua_msgh as the handler. */
bool lua_exec_str(lua_State *L, const char *src);

/** Executes the Lua code in file \p path with \ref lua_msgh as the handler. */
bool lua_exec_file(lua_State *L, const char *path);

#endif
