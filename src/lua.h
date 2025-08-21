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

/**
  * Lua function to \ref exec a command.
  * The arguments are passed as \c argv, with the first argument as \c file.
  */
int lua_exec(lua_State *L);

/**
  * Lua function to execute a filter command.
  * \see lua_exec and \see exec_filter.  Similar to \c lua_exec but takes the
  * input as an extra first parameter (can be \c nil) and returns the output.
  */
int lua_exec_filter(lua_State *L);

/** \see notification_send. */
int lua_notification_send(lua_State *L);

/** \see notification_update. */
int lua_notification_update(lua_State *L);

#endif
