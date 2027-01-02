#include "testing.h"
#include "../biomenoise.h"
#include "../terrainnoise.h"

static int test_perlin_1_17_change() {
    int ret = 0;

    // see https://github.com/xpple/cubiomes/pull/47
    ASSERT_EQ(ret, getEndSurfaceHeight(MC_1_16_5, 0, -108, 16), 48);
    ASSERT_EQ(ret, getEndSurfaceHeight(MC_1_17, 0, -108, 16), 50);

    return ret;
}

static int test_interpolated_density_1_18() {
    int ret = 0;

    TerrainNoise tn;
    memset(&tn, 0, sizeof(tn));
    setupTerrainNoise(&tn, MC_1_21_1, 0);
    initTerrainNoise(&tn, 2264904ULL, DIM_OVERWORLD);

    ASSERT_NONZERO(ret, sampleInterpolatedDensity18(&tn, 736, 69, -240) > 0.0);
    ASSERT_NONZERO(ret, sampleInterpolatedDensity18(&tn, 736, 70, -240) <= 0.0);
    ASSERT_NONZERO(ret, sampleInterpolatedDensity18(&tn, 699, 64, -237) > 0.0);
    ASSERT_NONZERO(ret, sampleInterpolatedDensity18(&tn, 699, 65, -237) <= 0.0);
    ASSERT_NONZERO(ret, sampleInterpolatedDensity18(&tn, 727, 68, -249) > 0.0);
    ASSERT_NONZERO(ret, sampleInterpolatedDensity18(&tn, 727, 69, -249) <= 0.0);
    ASSERT_NONZERO(ret, sampleInterpolatedDensity18(&tn, 736, -65, -240) == -1.0);

    // steep mountain boundary where interpolating before postProcess fixes a 1-block discrepancy
    initTerrainNoise(&tn, 2ULL, DIM_OVERWORLD);
    ASSERT_NONZERO(ret, sampleInterpolatedDensity18(&tn, -586, 126, -1474) > 0.0);
    ASSERT_NONZERO(ret, sampleInterpolatedDensity18(&tn, -586, 127, -1474) <= 0.0);

    // pre-1.18 and non-Overworld must safely return -1.0 without corrupting SurfaceNoise
    memset(&tn, 0, sizeof(tn));
    setupTerrainNoise(&tn, MC_1_17_1, 0);
    initTerrainNoise(&tn, 2264904ULL, DIM_OVERWORLD);
    ASSERT_NONZERO(ret, sampleInterpolatedDensity18(&tn, 736, 69, -240) == -1.0);

    memset(&tn, 0, sizeof(tn));
    setupTerrainNoise(&tn, MC_1_21_1, 0);
    initTerrainNoise(&tn, 2264904ULL, DIM_NETHER);
    ASSERT_NONZERO(ret, sampleInterpolatedDensity18(&tn, 736, 69, -240) == -1.0);

    return ret;
}

int main() {
    int ret = 0;

    ret += test_perlin_1_17_change();
    ret += test_interpolated_density_1_18();

    return ret;
}
