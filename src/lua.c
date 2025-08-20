#include "lua.h"

#include <lua.h>
#include <lauxlib.h>

#include "log.h"

int lua_msgh(lua_State *L) {
    luaL_traceback(L, L, lua_tostring(L, 1), 0);
    log_err("lua: %s\n", lua_tostring(L, -1));
    return 0;
}

bool lua_exec_str(lua_State *L, const char *src) {
    lua_pushcfunction(L, lua_msgh);
    luaL_loadstring(L, src);
    return lua_pcall(L, 0, 0, -2) == LUA_OK
        || (lua_pop(L, 1), false);
}

bool lua_exec_file(lua_State *L, const char *path) {
    lua_pushcfunction(L, lua_msgh);
    luaL_loadfile(L, path);
    return lua_pcall(L, 0, 0, -2) == LUA_OK
        || (lua_pop(L, 1), false);
}
