#include "tests.h"

#include <errno.h>

#include <strata/log.h>

static bool test_log(void) {
    FILE *const tmp = tmpfile();
    log_set(tmp);
    log_err("log\n");
    errno = ENOENT;
    log_errno("with errno %d", ENOENT);
    const bool ret = CHECK_LOG(
        "log\n"
        "with errno 2: No such file or directory\n");
    fclose(tmp);
    log_set(NULL);
    return ret;
}

int main(void) {
    bool ret = true;
    ret = RUN(test_log) && ret;
    return !ret;
}
