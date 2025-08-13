#include "../path.h"

#include <assert.h>
#include <stdlib.h>
#include <string.h>

#include "../../log.h"
#include "../../string.h"

#define SEP '/'

static char *path_join_args(
    char v[static STRATA_MAX_PATH], size_t offset, va_list args)
{
    assert(offset < STRATA_MAX_PATH);
    char *p = v + offset;
    char *const e = p + STRATA_MAX_PATH;
    for(const char *s = va_arg(args, const char*);;) {
        if(!(p = string_copy(p, e, s)))
            break;
        if(!(s = va_arg(args, const char*)))
            break;
        if(!(p = string_copy(p, e, (char[]){SEP, 0})))
            break;
    }
    if(!p)
        LOG_ERR("path too long: %.*s\n", STRATA_MAX_PATH, v);
    return p;
}

static char *cat(char v[static STRATA_MAX_PATH], const char *dst, ...) {
    va_list args;
    va_start(args, dst);
    char *const ret = path_join_args(v, (size_t)(dst - v), args);
    va_end(args);
    return ret;
}

char *path_join(char v[static STRATA_MAX_PATH], size_t offset, ...) {
    va_list args;
    va_start(args, offset);
    char *const ret = path_join_args(v, offset, args);
    va_end(args);
    return ret;
}

char *os_home_dir(char v[static STRATA_MAX_PATH]) {
    const char *const env = getenv("HOME");
    if(!env)
        return LOG_ERR("$HOME not set\n", 0), NULL;
    return path_join(v, 0, env, NULL);
}

char *os_conf_dir(char v[static STRATA_MAX_PATH], const char *home) {
    const char *const env = getenv("XDG_CONF_DIR");
    if(env)
        return path_join(v, 0, env, NULL);
    if(home)
        return path_join(v, 0, home, ".config", NULL);
    home = os_home_dir(v);
    return home ? cat(v, home, "", ".config", NULL) : NULL;
}
