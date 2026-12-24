#include "testing.h"
#include "../biomenoise.h"

static int test_perlin_1_17_change() {
    int ret = 0;

    // see https://github.com/xpple/cubiomes/pull/47
    ASSERT_EQ(ret, getEndSurfaceHeight(MC_1_16_5, 0, -108, 16), 48);
    ASSERT_EQ(ret, getEndSurfaceHeight(MC_1_17, 0, -108, 16), 50);

    return ret;
}

int main() {
    int ret = 0;

    ret += test_perlin_1_17_change();

    return ret;
}
