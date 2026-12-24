#include "testing.h"
#include "../features/ore.h"

static int test_ore_salts() {
    int ret = 0;

    for (int mc = MC_1_13; mc <= MC_NEWEST; ++mc) {
        for (int biome = 0; biome <= ice_caves; ++biome) {
            if (!biomeExists(mc, biome)) {
                continue;
            }

            int salts[ORE_NUM] = {0};
            for (int oreType = 0; oreType < ORE_NUM; ++oreType) {
                OreConfig oconf;
                if (!getOreConfig(oreType, mc, biome, &oconf)) {
                    continue;
                }
                if (!isViableOreBiome(mc, oreType, biome)) {
                    continue;
                }

                salts[oreType] = oconf.step * 10000 + oconf.index;
            }

            for (int i = 0; i < ORE_NUM; ++i) {
                int salt1 = salts[i];
                if (salt1 == 0) {
                    continue;
                }

                for (int j = i + 1; j < ORE_NUM; ++j) {
                    int salt2 = salts[j];
                    if (salt2 == 0) {
                        continue;
                    }
                    ASSERT_NEQ(ret, salt1, salt2);
                }
            }
        }
    }

    return ret;
}

int main() {
    int ret = 0;

    ret += test_ore_salts();

    return ret;
}
