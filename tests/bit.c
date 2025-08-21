#include "tests.h"

#include <strata/bit.h>

bool test_popcount(void) {
    return ASSERT_EQ(bit_popcount(0b000), 0)
        && ASSERT_EQ(bit_popcount(0b001), 1)
        && ASSERT_EQ(bit_popcount(0b010), 1)
        && ASSERT_EQ(bit_popcount(0b011), 2)
        && ASSERT_EQ(bit_popcount(0b100), 1)
        && ASSERT_EQ(bit_popcount(0b101), 2)
        && ASSERT_EQ(bit_popcount((size_t)-2), SIZE_WIDTH - 1)
        && ASSERT_EQ(bit_popcount((size_t)-1), SIZE_WIDTH);
}

bool test_clz(void) {
    return ASSERT_EQ(bit_clz(0b000), SIZE_WIDTH)
        && ASSERT_EQ(bit_clz(0b001), SIZE_WIDTH - 1)
        && ASSERT_EQ(bit_clz(0b010), SIZE_WIDTH - 2)
        && ASSERT_EQ(bit_clz(0b011), SIZE_WIDTH - 2)
        && ASSERT_EQ(bit_clz(0b100), SIZE_WIDTH - 3)
        && ASSERT_EQ(bit_clz(SIZE_MAX >> 2), 2)
        && ASSERT_EQ(bit_clz(SIZE_MAX >> 1), 1)
        && ASSERT_EQ(bit_clz(SIZE_MAX - 4), 0)
        && ASSERT_EQ(bit_clz(SIZE_MAX - 1), 0)
        && ASSERT_EQ(bit_clz(SIZE_MAX), 0);
}

bool test_round_up_pow2(void) {
    return ASSERT_EQ(bit_round_up_pow2(0b000), 0b1)
        && ASSERT_EQ(bit_round_up_pow2(0b001), 0b1)
        && ASSERT_EQ(bit_round_up_pow2(0b010), 0b10)
        && ASSERT_EQ(bit_round_up_pow2(0b011), 0b100)
        && ASSERT_EQ(bit_round_up_pow2(0b100), 0b100)
        && ASSERT_EQ(bit_round_up_pow2(0b101), 0b1000)
        && ASSERT_EQ(bit_round_up_pow2(0b110), 0b1000)
        && ASSERT_EQ(bit_round_up_pow2(0b111), 0b1000)
        && ASSERT_EQ(bit_round_up_pow2(0b1000), 0b1000);
}

int main(void) {
    bool ret = true;
    ret = RUN(test_popcount) && ret;
    ret = RUN(test_clz) && ret;
    ret = RUN(test_round_up_pow2) && ret;
    return !ret;
}
