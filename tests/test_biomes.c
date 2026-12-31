#include "testing.h"
#include "../generator.h"

static int test_biomes_beta_1_7() {
    int ret = 0;

    Generator g;
    setupGenerator(&g, MC_B1_7, 0);

    // Fingerprint the biome grid with terrain-based ocean classification enabled.
    const uint64_t seeds[] = {0, 1, 2, 10, 100, 262, 1000};
    uint32_t hash = 2166136261u;
    for (size_t i = 0; i < sizeof(seeds) / sizeof(seeds[0]); i++) {
        applySeed(&g, DIM_OVERWORLD, seeds[i]);
        for (int x = -16; x <= 16; x += 4) {
            for (int z = -16; z <= 16; z += 4) {
                int biome = getBiomeAt(&g, 4, x, 0, z);
                hash = (hash ^ (uint32_t)biome) * 16777619u;
            }
        }
    }
    ASSERT_EQ(ret, hash, 3282786081u);

    applySeed(&g, DIM_OVERWORLD, 262);
    ASSERT_EQ(ret, getBiomeAt(&g, 1, 0, 0, 0), shrubland);
    ASSERT_EQ(ret, getBiomeAt(&g, 4, 0, 0, 0), forest);
    ASSERT_EQ(ret, getBiomeAt(&g, 16, 0, 0, 0), forest);

    return ret;
}

static int test_biomes_1_16_5() {
    int ret = 0;

    Generator g;
    setupGenerator(&g, MC_1_16_5, 0);

    applySeed(&g, DIM_OVERWORLD, 1437905338718953247ULL);
    ASSERT_EQ(ret, getBiomeAt(&g, 4, 3611 - 8, 0, -141), wooded_badlands_plateau);
    ASSERT_EQ(ret, getBiomeAt(&g, 4, -54 >> 2, 0, -23 >> 2), cold_ocean);
    ASSERT_EQ(ret, getBiomeAt(&g, 4, 68 >> 2, 0, 47 >> 2), mushroom_fields);
    ASSERT_EQ(ret, getBiomeAt(&g, 4, 186 >> 2, 0, 249 >> 2), frozen_ocean);
    ASSERT_EQ(ret, getBiomeAt(&g, 4, 3256313 >> 2, 0, -3265404 >> 2), forest);

    ASSERT_EQ(ret, getBiomeAt(&g, 1, -47, 0, -64), mushroom_field_shore);

    applySeed(&g, DIM_NETHER, 1551515151585454ULL);
    ASSERT_EQ(ret, getBiomeAt(&g, 4, 181 >> 2, 0, 209 >> 2), crimson_forest);
    ASSERT_EQ(ret, getBiomeAt(&g, 4, 404 >> 2, 0, 416 >> 2), soul_sand_valley);
    ASSERT_EQ(ret, getBiomeAt(&g, 4, 308 >> 2, 0, 32 >> 2), basalt_deltas);

    applySeed(&g, DIM_END, 1551515151585454ULL);
    ASSERT_EQ(ret, getBiomeAt(&g, 1, 10000, 0, 10000), end_barrens);
    ASSERT_EQ(ret, getBiomeAt(&g, 1, 10000, 0, 10009), small_end_islands);
    ASSERT_EQ(ret, getBiomeAt(&g, 1, 10000, 2, 10009), end_barrens);
    ASSERT_EQ(ret, getBiomeAt(&g, 1, 10000, 64, 10009), small_end_islands);

    return ret;
}

static int test_biomes_1_18_2() {
    int ret = 0;

    Generator g;
    setupGenerator(&g, MC_1_18_2, 0);
    applySeed(&g, DIM_NETHER, 12345);
    int biome = getBiomeAt(&g, 1, 0, 0, 0);
    ASSERT_EQ(ret, biome, nether_wastes);

    return ret;
}

static int test_biomes_26_3() {
    int ret = 0;

    Generator g;
    setupGenerator(&g, MC_26_3, 0);
    applySeed(&g, DIM_OVERWORLD, -3829811542736183482ULL);
    int biome = getBiomeAt(&g, 1, 68148, 77, 80990);
    ASSERT_EQ(ret, biome, dappled_forest);

    // MC-262252, before 26.4
    applySeed(&g, DIM_OVERWORLD, 0);
    ASSERT_EQ(ret, getBiomeAt(&g, 4, -448, 16, -308), dark_forest);

    return ret;
}

static int test_biomes_26_4() {
    int ret = 0;

    Generator g;
    setupGenerator(&g, MC_26_4, 0);
    applySeed(&g, DIM_OVERWORLD, 0);
    // MC-262252, after 26.4
    ASSERT_EQ(ret, getBiomeAt(&g, 4, -448, 16, -308), lush_caves);

    return ret;
}

static int test_end_rings() {
    // MC-159283
    int ret = 0;

    uint64_t seed = 856461443495910397ULL;
    int x = -371136, z = -64;

    Generator g;
    setupGenerator(&g, MC_26_2, 0);
    applySeed(&g, DIM_END, seed);
    ASSERT_EQ(ret, getBiomeAt(&g, 16, x >> 4, 0, z >> 4), end_barrens);
    ASSERT_EQ(ret, getBiomeAt(&g, 64, x >> 6, 0, z >> 6), end_barrens);
    ASSERT_EQ(ret, getEndSurfaceHeight(MC_26_2, seed, x, z), 0);

    setupGenerator(&g, MC_26_3, 0);
    applySeed(&g, DIM_END, seed);
    ASSERT_EQ(ret, getBiomeAt(&g, 16, x >> 4, 0, z >> 4), end_highlands);
    ASSERT_EQ(ret, getBiomeAt(&g, 64, x >> 6, 0, z >> 6), end_highlands);
    ASSERT_EQ(ret, getEndSurfaceHeight(MC_26_3, seed, x, z), 57);

    return ret;
}

static int test_dimension_switching() {
    int ret = 0;

    Generator g;
    setupGenerator(&g, MC_1_9, 0);

    applySeed(&g, DIM_END, 12345);
    ASSERT_EQ(ret, getBiomeAt(&g, 1, 133413, 0, -105937), small_end_islands);
    applySeed(&g, DIM_OVERWORLD, 12345);
    ASSERT_EQ(ret, getBiomeAt(&g, 1, 133413, 0, -105937), forest);

    return ret;
}

int main() {
    int ret = 0;

    ret += test_biomes_beta_1_7();
    ret += test_biomes_1_16_5();
    ret += test_biomes_1_18_2();
    ret += test_biomes_26_3();
    ret += test_biomes_26_4();
    ret += test_end_rings();
    ret += test_dimension_switching();

    return ret;
}
