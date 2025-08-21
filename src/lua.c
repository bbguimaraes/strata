#include "lua.h"

#include <lua.h>
#include <lauxlib.h>

#include "log.h"

#include "os/exec.h"
#include "os/mem.h"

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

int lua_exec(lua_State *L) {
    const int n = lua_gettop(L);
    const char **const v = STRATA_ALLOCA((size_t)(n + 1) * sizeof(*v));
    for(int i = 0; i != n; ++i)
        v[i] = luaL_checkstring(L, i + 1);
    v[n] = NULL;
    if(!exec(*v, v))
        return luaL_error(L, __func__);
    return 0;
}
