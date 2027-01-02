#include "testing.h"
#include "../finders.h"
#include "../generator.h"

// Yield a fixed sequence of callback results regardless of sample order.
struct SampleResults {
    int values[4];
    int index;
};

static int sample_result(Generator *g, int scale, int x, int y, int z, void *data) {
    (void)g; (void)scale; (void)x; (void)y; (void)z;
    struct SampleResults *s = data;
    return s->index < 4 ? s->values[s->index++] : -1;
}

static int test_biome_sampling() {
    int ret = 0;
    Generator g;
    uint64_t rng;
    setSeed(&rng, 0);
    Range box = {4, -1, -1, 2, 2, 16, 1};

    // A small disk at the origin leaves only one eligible point in this box.
    struct SampleResults miss = {{-1, 0, -1, -1}, 0};
    struct SampleResults hit = {{-1, 1, -1, -1}, 0};
    struct SampleResults empty = {{-1, -1, -1, -1}, 0};
    struct SampleResults cancelled = {{1, -2, -1, -1}, 0};
    ASSERT_EQ(ret, monteCarloBiomes(&g, box, &rng, 0.5, 0.95, sample_result, &miss), 0);
    ASSERT_EQ(ret, monteCarloBiomes(&g, box, &rng, 0.5, 0.95, sample_result, &hit), 1);
    ASSERT_EQ(ret, monteCarloBiomes(&g, box, &rng, 0.5, 0.95, sample_result, &empty), 0);
    ASSERT_EQ(ret, monteCarloBiomes(&g, box, &rng, 0.5, 0.95, sample_result, &cancelled), 0);
    ASSERT_EQ(ret, cancelled.index, 2);

    // Only the two eligible samples count towards coverage.
    struct SampleResults partial = {{1, 0, -1, -1}, 0};
    ASSERT_EQ(ret, monteCarloBiomes(&g, box, &rng, 0.5, 0.95, sample_result, &partial), 1);
    partial.index = 0;
    ASSERT_EQ(ret, monteCarloBiomes(&g, box, &rng, 0.51, 0.95, sample_result, &partial), 0);

    // Meeting the minimum exactly is sufficient.
    struct SampleResults half = {{1, 0, 1, 0}, 0};
    struct SampleResults all = {{1, 1, 1, 1}, 0};
    ASSERT_EQ(ret, monteCarloBiomes(&g, box, &rng, 0.5, 0.95, sample_result, &half), 1);
    ASSERT_EQ(ret, monteCarloBiomes(&g, box, &rng, 1.0, 0.95, sample_result, &all), 1);

    // A larger range samples with replacement and can also exhaust its budget.
    box.sx = box.sz = 8;
    miss.index = 0;
    ASSERT_EQ(ret, monteCarloBiomes(&g, box, &rng, 0.5, 0.95, sample_result, &miss), 0);
    return ret;
}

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

    ret += test_biome_sampling();
    ret += test_biomes_beta_1_7();
    ret += test_biomes_1_16_5();
    ret += test_biomes_1_18_2();
    ret += test_biomes_26_3();
    ret += test_biomes_26_4();
    ret += test_end_rings();
    ret += test_dimension_switching();

    return ret;
}
