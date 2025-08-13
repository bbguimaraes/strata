#include "tests.h"

#include <strata/os/path.h>

static FILE *tmp = NULL;

bool test_path_join(void) {
    char buffer[STRATA_MAX_PATH];
    const char *ret = path_join(buffer, 0, "path", "to", "file", NULL);
    const char expected[] =  "path/to/file";
    return ASSERT_STR_EQ(buffer, expected)
        && ASSERT_EQ(ret, buffer + ARRAY_SIZE(expected) - 1);
}

bool test_path_join_full(void) {
    char buffer[STRATA_MAX_PATH];
    char full[STRATA_MAX_PATH];
    memset(full, 'x', ARRAY_SIZE(full) - 1);
    full[ARRAY_SIZE(full) - 1] = 0;
    const char *ret = path_join(buffer, 0, full);
    return ASSERT_STR_EQ(buffer, full)
        && ASSERT_EQ(ret, buffer + ARRAY_SIZE(full) - 1);
}

bool test_path_join_exceeded(void) {
    char buffer[STRATA_MAX_PATH];
    char full[STRATA_MAX_PATH];
    memset(full, 'x', ARRAY_SIZE(full));
    log_set(tmp);
    const char *ret = path_join(buffer, 0, full);
    log_set(NULL);
    return ASSERT_STR_EQ_N(buffer, full, ARRAY_SIZE(buffer))
        && ASSERT_EQ(ret, NULL);
}

int main(void) {
    tmp = tmpfile();
    bool ret = true;
    ret = RUN(test_path_join) && ret;
    ret = RUN(test_path_join_full) && ret;
    ret = RUN(test_path_join_exceeded) && ret;
    return !ret;
}
