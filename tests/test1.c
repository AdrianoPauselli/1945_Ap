#include "clove-unit.h"

#define CLOVE_SUITE_NAME GameTests
#include "clove-unit.h"
#include "game.h"

CLOVE_TEST(clamp_keeps_value_inside_range)
{
    CLOVE_INT_EQ(5, clamp_int(5, 0, 10));
}

CLOVE_TEST(clamp_limits_low_values)
{
    CLOVE_INT_EQ(0, clamp_int(-3, 0, 10));
}

CLOVE_TEST(clamp_limits_high_values)
{
    CLOVE_INT_EQ(10, clamp_int(99, 0, 10));
}