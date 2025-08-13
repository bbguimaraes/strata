#include "tests.h"

#include <strata/string.h>

bool string_copy_empty(void) {
    char buffer[8];
    const char src[] = "";
    const char *const ret = string_copy(buffer, ARRAY_END(buffer), src);
    return ASSERT_STR_EQ(buffer, src)
        && ASSERT_EQ(ret, buffer);
}

bool string_copy_not_full(void) {
    char buffer[8];
    const char src[] = "012";
    const char *const ret = string_copy(buffer, ARRAY_END(buffer), src);
    return ASSERT_STR_EQ(buffer, src)
        && ASSERT_EQ(ret, buffer + sizeof(src) - 1);
}

bool string_copy_full(void) {
    char buffer[8];
    const char src[] = "0123456";
    const char *const ret = string_copy(buffer, ARRAY_END(buffer), src);
    return ASSERT_STR_EQ(buffer, src)
        && ASSERT_EQ(ret, ARRAY_END(buffer) - 1);
}

bool string_copy_exceed(void) {
    char buffer[8];
    const char src[] = "01234567";
    const char *const ret = string_copy(buffer, ARRAY_END(buffer), src);
    return ASSERT_STR_EQ_N(buffer, src, sizeof(buffer))
        && ASSERT(!ret);
}

bool string_copy_cat(void) {
    char buffer[8];
    char *const e = ARRAY_END(buffer);
    char *const ret0 = string_copy(buffer, e, "0123");
    char *const ret1 = string_copy(ret0, e, "4567");
    return ASSERT_STR_EQ_N(buffer, "01234567", sizeof(buffer))
        && ASSERT_EQ(ret0, buffer + 4)
        && ASSERT(!ret1);
}

int main(void) {
    bool ret = true;
    ret = RUN(string_copy_empty) && ret;
    ret = RUN(string_copy_not_full) && ret;
    ret = RUN(string_copy_full) && ret;
    ret = RUN(string_copy_exceed) && ret;
    ret = RUN(string_copy_cat) && ret;
    return !ret;
}
