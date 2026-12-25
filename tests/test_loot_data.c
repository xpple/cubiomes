#include "testing.h"
#include "../finders.h"
#include "../features/mineshaft.h"
#include "../features/stronghold.h"
#include "../features/village.h"
#include "../loot/items.h"
#include "../loot/loot_tables.h"
#include "../loot/mc_loot.h"

static int test_village_loot_1_8_9() {
    int ret = 0;

    uint64_t seed = 2774189717356022016ULL;
    int mc = MC_1_8_9;

    Generator g;
    setupGenerator(&g, mc, 0);
    applySeed(&g, DIM_OVERWORLD, seed);

    int x = 112, z = -464;

    Piece *pieces = malloc((VILLAGE_PIECES_MAX + 1) * sizeof(Piece));
    int count = getVillagePieces(pieces, &g, x >> 4, z >> 4);
    ASSERT_POSITIVE(ret, count);

    VillageItemStack items[27];
    getVillageBlacksmithInventory(pieces, count, mc, seed, items);
    free(pieces);

    static const uint32_t indexMask = (1u << 2) | (1u << 5) | (1u << 14);
    static const VillageItemStack chestData[] = {
        {ITEM_IRON_CHESTPLATE, 1},
        {ITEM_IRON_SWORD, 1},
        {ITEM_IRON_INGOT, 5},
    };

    int offset = 0;
    for (int i = 0; i < 27; ++i) {
        VillageItemStack item = items[i];
        if (!((1u << i) & indexMask)) {
            ASSERT_EQ(ret, item.type, ITEM_AIR);
            ASSERT_EQ(ret, item.count, 0);
            continue;
        }
        int idx = offset++;
        ASSERT_EQ(ret, item.type, chestData[idx].type);
        ASSERT_EQ(ret, item.count, chestData[idx].count);
    }
    return ret;
}

static int test_outpost_loot_1_21_11() {
    int ret = 0;

    uint64_t seed = -7594343816690189614L;
    int structure = Outpost;
    int mc = MC_1_21_9;

    StructureSaltConfig saltConfig;
    // in 1.18+ the salts do not depend on the biome
    ASSERT_NONZERO(ret, getStructureSaltConfig(structure, mc, -1, &saltConfig));

    int x = 1344;
    int z = -9872;

    StructureVariant sv;
    // the biome does not matter for the outpost variant
    ASSERT_NONZERO(ret, getVariant(&sv, structure, mc, seed, x, z, -1));

    Piece piece;
    int numPieces = getStructurePieces(&piece, 1, structure, saltConfig, &sv, mc, seed, x, z);
    ASSERT_EQ(ret, numPieces, 1);

    const char *lootTable = piece.lootTables[0];

    ASSERT_STR_EQ(ret, lootTable, "chests/pillager_outpost");
    uint64_t lootSeed = piece.lootSeeds[0];
    const LootTableContext *ltc;
    LootTableState state = {0};

    ASSERT_NONZERO(ret, init_loot_table_name(&ltc, lootTable, mc));
    set_loot_seed(&state, lootSeed);
    generate_loot(ltc, &state);

    int hasFortune1Book = 0;

    int lootCount = state.generated_item_count;
    for (int lootIdx = 0; lootIdx < lootCount; lootIdx++) {
        ItemStack itemStack = state.generated_items[lootIdx];
        int itemId = get_global_item_id(ltc, itemStack.item);
        if (itemId != ITEM_BOOK) {
            continue;
        }
        EnchantInstance *enchantments = itemStack.enchantments;
        int enchantmentCount = itemStack.enchantment_count;
        for (int enchantmentIdx = 0; enchantmentIdx < enchantmentCount; enchantmentIdx++) {
            EnchantInstance enchantInstance = enchantments[enchantmentIdx];
            int itemEnchantment = enchantInstance.enchantment;
            if (itemEnchantment != FORTUNE) {
                continue;
            }
            int level = enchantInstance.level;
            if (level != 1) {
                continue;
            }
            hasFortune1Book = 1;
        }
    }

    ASSERT_TRUE(ret, hasFortune1Book);

    return ret;
}

static int test_jungle_pyramid_loot_26_2() {
    int ret = 0;

    uint64_t seed = -4911581849163216631ULL;
    int structure = Jungle_Pyramid;
    int mc = MC_26_2;

    int x = 256;
    int z = -2016;

    StructureSaltConfig saltConfig;
    // in 1.18+ the salts do not depend on the biome
    ASSERT_NONZERO(ret, getStructureSaltConfig(structure, mc, -1, &saltConfig));

    Piece piece;
    // variant is not used for jungle pyramids
    int numPieces = getStructurePieces(&piece, 1, structure, saltConfig, NULL, mc, seed, x, z);
    ASSERT_EQ(ret, numPieces, 1);
    ASSERT_EQ(ret, piece.chestCount, 4);

    const char *lootTable1 = piece.lootTables[0];
    uint64_t lootSeed1 = piece.lootSeeds[0];
    ASSERT_STR_EQ(ret, lootTable1, "chests/jungle_temple_dispenser");
    ASSERT_EQ(ret, lootSeed1, 230780238426740339ULL);

    const char *lootTable2 = piece.lootTables[1];
    uint64_t lootSeed2 = piece.lootSeeds[1];
    ASSERT_STR_EQ(ret, lootTable2, "chests/jungle_temple_dispenser");
    ASSERT_EQ(ret, lootSeed2, 318519966113226178ULL);

    const char *lootTable3 = piece.lootTables[2];
    uint64_t lootSeed3 = piece.lootSeeds[2];
    ASSERT_STR_EQ(ret, lootTable3, "chests/jungle_temple");
    ASSERT_EQ(ret, lootSeed3, -894605277458083196ULL);

    const char *lootTable4 = piece.lootTables[3];
    uint64_t lootSeed4 = piece.lootSeeds[3];
    ASSERT_STR_EQ(ret, lootTable4, "chests/jungle_temple");
    ASSERT_EQ(ret, lootSeed4, 3293249825004981781ULL);

    return ret;
}

static int test_mineshaft_loot_26_3() {
    int ret = 0;
    uint64_t seed = 3369970434276511809ULL;
    int mc = MC_26_3;

    int x = 112, z = -48;

    StructureSaltConfig saltConfig;
    ASSERT_NONZERO(ret, getStructureSaltConfig(Mineshaft, mc, old_growth_birch_forest, &saltConfig));

    Piece *pieces = malloc(200 * sizeof(Piece));
    int count = getMineshaftLoot(pieces, 200, saltConfig, mc, seed, x >> 4, z >> 4);
    ASSERT_EQ(ret, count, 150);

    const int lootIndices[] = {3, 32, 36, 92, 102, 126, 129, 140, 148, -1};
    uint64_t indexMask[(150 >> 6) + 1] = {0};
    for (int i = 0; lootIndices[i] != -1; i++) indexMask[lootIndices[i] >> 6] |= (1ULL << (lootIndices[i] & 63));
    const struct { Pos pos; uint64_t ls; } lootData[] = {
        {{120, -20}, -4041050700429928222ULL},
        {{104, -17}, -6582812262988681321ULL},
        {{89,    0}, -6021927060282425232ULL},
        {{128, -46}, -3843451099099621343ULL},
        {{156, -65}, 7194228460717663736ULL},
        {{160, -28}, 8746672172609158251ULL},
        {{155, -20}, -639644489539700087ULL}, // inaccuracy, does not actually generate
        {{154, -17}, -8781631419607476400ULL}, // inaccuracy, does not actually generate
        {{189, -18}, 4897799277421823215ULL},
    };

    int offset = 0;
    for (int i = 0; i < count; i++) {
        Piece piece = pieces[i];
        if (!(indexMask[i >> 6] & (1ULL << (i & 63)))) {
            ASSERT_EQ(ret, piece.chestCount, 0);
            continue;
        }

        int idx = offset++;
        ASSERT_EQ(ret, piece.chestCount, 1);
        ASSERT_EQ(ret, piece.chestPoses[0].x, lootData[idx].pos.x);
        ASSERT_EQ(ret, piece.chestPoses[0].z, lootData[idx].pos.z);
        ASSERT_EQ(ret, piece.lootSeeds[0], lootData[idx].ls);
        ASSERT_STR_EQ(ret, piece.lootTables[0], "chests/abandoned_mineshaft");
    }
    free(pieces);

    return ret;
}

static int test_stronghold_loot_26_3() {
    int ret = 0;
    uint64_t seed = 6813112401348474747ULL;
    int mc = MC_26_3;

    int x = 3620, z = 11092;

    StructureSaltConfig saltConfig;
    ASSERT_NONZERO(ret, getStructureSaltConfig(Stronghold, mc, -1, &saltConfig));

    Piece *pieces = calloc(200, sizeof(Piece));
    int count = getStrongholdLoot(pieces, 200, saltConfig, mc, seed, x >> 4, z >> 4);
    ASSERT_EQ(ret, count, 200);

    const int lootIndices[] = {2, 4, 7, 18, 31, 33, 43, 48, -1};
    uint64_t indexMask[(200 >> 6) + 1] = {0};
    for (int i = 0; lootIndices[i] != -1; i++) indexMask[lootIndices[i] >> 6] |= (1ULL << (lootIndices[i] & 63));
    const struct { Pos pos; uint64_t ls; const char *lootTable; } lootData[] = {
        {{3642, 11091}, -7783917009199580571ULL, "chests/stronghold_crossing"},
        {{3632, 11083}, 1707677396999511439ULL, "chests/stronghold_corridor"},
        {{3648, 11094}, -6783316198500537794ULL, "chests/stronghold_corridor"},
        {{3657, 11076}, 6438059911862607198ULL, "chests/stronghold_corridor"},
        {{3623, 11068}, 6311473853180359809ULL, "chests/stronghold_crossing"},
        {{3663, 11063}, 32654030035791926ULL, "chests/stronghold_corridor"}, // incorrect due to cave, ls should be 1231928029319791275
        {{3606, 11096}, -1374795455116478569ULL, "chests/stronghold_library"},
        {{3610, 11105}, -6364935338105936614ULL, "chests/stronghold_library"},
        {{3662, 11105}, 7403474397850315272ULL, "chests/stronghold_library"},
        {{3671, 11101}, 8877412670680680006ULL, "chests/stronghold_library"},
    };

    int offset = 0;
    for (int i = 0; i < count; i++) {
        Piece piece = pieces[i];
        if (!(indexMask[i >> 6] & (1ULL << (i & 63)))) {
            ASSERT_EQ(ret, piece.chestCount, 0);
            continue;
        }

        ASSERT_NONZERO(ret, piece.chestCount);

        for (int j = 0; j < piece.chestCount; j++) {
            int idx = offset++;
            ASSERT_EQ(ret, piece.chestPoses[j].x, lootData[idx].pos.x);
            ASSERT_EQ(ret, piece.chestPoses[j].z, lootData[idx].pos.z);
            ASSERT_EQ(ret, piece.lootSeeds[j], lootData[idx].ls);
            ASSERT_STR_EQ(ret, piece.lootTables[j], lootData[idx].lootTable);
        }
    }
    free(pieces);

    return ret;
}

static int test_abandoned_camp_loot_26_3() {
    int ret = 0;

    uint64_t seed = -3829811542736183482ULL;
    int structure = Abandoned_Camp;
    int mc = MC_26_3;

    Generator g;
    setupGenerator(&g, mc, 0);
    applySeed(&g, DIM_OVERWORLD, seed);

    int x = 224;
    int z = -384;

    int biome = getBiomeAt(&g, 4, x >> 2, 320 >> 2, z >> 2);
    ASSERT_EQ(ret, biome, savanna);

    StructureSaltConfig saltConfig;
    ASSERT_NONZERO(ret, getStructureSaltConfig(structure, mc, biome, &saltConfig));

    StructureVariant sv;
    ASSERT_NONZERO(ret, getVariant(&sv, structure, mc, seed, x, z, biome));

    Piece pieces[2];
    int numPieces = getStructurePieces(pieces, 2, structure, saltConfig, &sv, mc, seed, x, z);
    ASSERT_EQ(ret, numPieces, 2);

    Piece tentPiece = pieces[0];
    ASSERT_EQ(ret, tentPiece.type, 9); // tent_savanna_9
    ASSERT_STR_EQ(ret, tentPiece.lootTables[0], "barrels/abandoned_camp_barrel");
    ASSERT_EQ(ret, tentPiece.lootSeeds[0], -5681689646423109866ULL);

    Piece campPiece = pieces[1];
    ASSERT_EQ(ret, campPiece.type - 30, 14); // campsite_default_special_14
    ASSERT_STR_EQ(ret, campPiece.lootTables[0], "barrels/abandoned_camp_barrel");
    ASSERT_EQ(ret, campPiece.lootSeeds[0], 4514331715204795226ULL);

    return ret;
}

int main() {
    int ret = 0;

    ret += test_village_loot_1_8_9();
    ret += test_outpost_loot_1_21_11();
    ret += test_jungle_pyramid_loot_26_2();
    ret += test_mineshaft_loot_26_3();
    ret += test_stronghold_loot_26_3();
    ret += test_abandoned_camp_loot_26_3();

    return ret;
}
