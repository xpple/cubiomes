#include "testing.h"
#include "../features/overworld_fossil.h"

int main() {
    int ret = 0;
    const uint64_t seed = 12345ULL;
    const struct { int mc, type; Pos chunk; Pos3 pos; int rot, fossilIndex, numOreBlocks; } test_data[] = {
        // 1.13 only determines the generating chunk
        {MC_1_13,   Coal_Fossil,    {-193, 114}, {-3088,   0,  1824}, -1, -1, -1},
        {MC_1_16_1, Coal_Fossil,    {-192, 108}, {-3071,  43,  1739},  3,  2,  9},
        {MC_26_3,   Coal_Fossil,    {-185, 103}, {-2950,  42,  1643},  0,  0,  5},
        {MC_26_3,   Diamond_Fossil, {-172,  68}, {-2738, -43,  1095},  1,  7,  3},
        {MC_26_3,   Diamond_Fossil, {-146, -89}, {-2333, -54, -1415},  2,  2, 14},
    };

    for (size_t i = 0; i < sizeof(test_data) / sizeof(test_data[0]); ++i) {
        TerrainNoise tn = {0};
        setupTerrainNoise(&tn, test_data[i].mc, 0);
        initTerrainNoise(&tn, seed, DIM_OVERWORLD);
        StructureSaltConfig ssconf = {0};
        ASSERT_NONZERO(ret, getOverworldFossilSalt(test_data[i].type, test_data[i].mc, desert, &ssconf));

        FossilVariant variant = {0};
        int viable = isViableOverworldFossil(test_data[i].chunk.x, test_data[i].chunk.z, test_data[i].type, &tn, ssconf, &variant);
        ASSERT_NONZERO(ret, viable);
        if (!viable) {
            continue;
        }

        ASSERT_EQ(ret, variant.pos.x, test_data[i].pos.x);
        ASSERT_EQ(ret, variant.pos.y, test_data[i].pos.y);
        ASSERT_EQ(ret, variant.pos.z, test_data[i].pos.z);
        if (test_data[i].rot >= 0) {
            ASSERT_EQ(ret, variant.rot, test_data[i].rot);
            ASSERT_EQ(ret, variant.fossilIndex, test_data[i].fossilIndex);
        }
        ASSERT_EQ(ret, variant.numOreBlocks, test_data[i].numOreBlocks);
    }
    return ret;
}
