#include "lua.h"

#include <stdlib.h>

#include <lua.h>
#include <lauxlib.h>

#include "buffer.h"
#include "log.h"

#include "os/exec.h"
#include "os/mem.h"
#include "os/notify.h"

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

int lua_exec_filter(lua_State *L) {
    const int n = lua_gettop(L) - 1;
    struct buffer input, output = {0};
    input.p = (char*)luaL_checklstring(L, 1, &input.n);
    const char **const v = STRATA_ALLOCA((size_t)(n + 1) * sizeof(*v));
    for(int i = 0; i != n; ++i)
        v[i] = luaL_checkstring(L, i + 2);
    v[n] = NULL;
    if(!exec_filter(*v, v, input, &output))
        return luaL_error(L, __func__);
    lua_pushlstring(L, output.p, output.n);
    free(output.p);
    return 1;
}

int lua_notification_send(lua_State *L) {
    const bool has_value = lua_isinteger(L, 3);
    const int value = has_value ? (int)lua_tointeger(L, 3) : 0;
    const notification_id id = notification_send(
        lua_tostring(L, 1), lua_tostring(L, 2),
        has_value ? &value : NULL);
    if(id == -1)
        return luaL_error(L, "%s", __func__);
    lua_pushinteger(L, id);
    return 1;
}

int lua_notification_update(lua_State *L) {
    const bool has_value = lua_isinteger(L, 4);
    const int value = has_value ? (int)lua_tointeger(L, 4) : 0;
    return notification_update(
        (notification_id)lua_tointeger(L, 1),
        lua_tostring(L, 2),
        lua_tostring(L, 3),
        has_value ? &value : NULL
    ) ? 0 : luaL_error(L, "%s", __func__);
}
