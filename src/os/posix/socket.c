#include <string.h>

#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>

#include "../../log.h"

#include "../io.h"
#include "../socket.h"

static bool set_addr_path(struct sockaddr_un *addr, const char *path) {
    const int max_len = 103;
    strncpy(addr->sun_path, path, max_len);
    if(!addr->sun_path[max_len - 1])
        return true;
    LOG_ERR("path too long: %s", path);
    return false;
}

int socket_create_unix(const char *path, int backlog) {
    int fd = socket(AF_UNIX, SOCK_STREAM, 0);
    if(fd == -1)
        return LOG_ERRNO("socket", 0), -1;
    if(!path)
        return fd;
    struct sockaddr_un addr = {0};
    addr.sun_family = AF_UNIX;
    if(!set_addr_path(&addr, path))
        goto err;
    if(bind(fd, (const struct sockaddr*)&addr, sizeof(addr)) == -1) {
        LOG_ERRNO("bind(%s)", path);
        goto err;
    }
    if(listen(fd, backlog) == -1) {
        LOG_ERRNO("bind(%s)", path);
        goto err;
    }
    return fd;
err:
    socket_destroy(path, fd);
    return -1;
}

bool socket_destroy(const char *path, int fd) {
    bool ret = true;
    ret = file_close(fd) && ret;
    if(unlink(path) == -1) {
        LOG_ERRNO("unlink(%s)", path);
        ret = false;
    }
    return ret;
}

int socket_accept(const char *path, int fd) {
    struct sockaddr_un addr;
    socklen_t n = sizeof(addr);
    const int ret = accept(fd, (struct sockaddr*)&addr, &n);
    if(ret == -1)
        LOG_ERRNO("accept(%s)", path);
    return ret;
}

int socket_connect(const char *path) {
    const int fd = socket(AF_UNIX, SOCK_STREAM, 0);
    if(fd == -1)
        return LOG_ERRNO("socket", 0), -1;
    struct sockaddr_un addr = {0};
    addr.sun_family = AF_UNIX;
    if(!set_addr_path(&addr, path))
        goto err;
    if(connect(fd, (const struct sockaddr*)&addr, sizeof(addr)) == -1) {
        LOG_ERRNO("connect(%s)", path);
        goto err;
    }
    return fd;
err:
    file_close(fd);
    return -1;
}
