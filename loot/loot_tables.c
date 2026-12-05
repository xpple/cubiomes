#include <stdio.h>
#include <string.h>

#include "loot_tables.h"
#include "loot_table_context.h"
#include "../biomes.h"

#include "loot_tables/barrels/abandoned_camp_barrel_26_3.h"
#include "loot_tables/chests/abandoned_camp_common_chest_26_3.h"
#include "loot_tables/chests/abandoned_camp_secret_chest_26_3.h"
#include "loot_tables/chests/abandoned_mineshaft_1_13.h"
#include "loot_tables/chests/abandoned_mineshaft_1_17.h"
#include "loot_tables/chests/abandoned_mineshaft_1_21_1.h"
#include "loot_tables/chests/abandoned_mineshaft_26_2.h"
#include "loot_tables/chests/bastion_bridge_1_16_1.h"
#include "loot_tables/chests/bastion_bridge_1_16_5.h"
#include "loot_tables/chests/bastion_bridge_1_20.h"
#include "loot_tables/chests/bastion_other_1_16_1.h"
#include "loot_tables/chests/bastion_other_1_16_5.h"
#include "loot_tables/chests/bastion_other_1_20.h"
#include "loot_tables/chests/bastion_other_1_21_1.h"
#include "loot_tables/chests/bastion_other_1_21_9.h"
#include "loot_tables/chests/buried_treasure_1_13.h"
#include "loot_tables/chests/buried_treasure_1_18.h"
#include "loot_tables/chests/buried_treasure_1_21_11.h"
#include "loot_tables/chests/desert_pyramid_1_13.h"
#include "loot_tables/chests/desert_pyramid_1_20.h"
#include "loot_tables/chests/desert_pyramid_1_21_6.h"
#include "loot_tables/chests/desert_pyramid_1_21_9.h"
#include "loot_tables/chests/desert_pyramid_1_21_11.h"
#include "loot_tables/chests/end_city_treasure_1_13.h"
#include "loot_tables/chests/end_city_treasure_1_20.h"
#include "loot_tables/chests/end_city_treasure_1_21_9.h"
#include "loot_tables/chests/end_city_treasure_1_21_11.h"
#include "loot_tables/chests/igloo_chest_1_13.h"
#include "loot_tables/chests/igloo_chest_26_4.h"
#include "loot_tables/chests/jungle_temple_1_13.h"
#include "loot_tables/chests/jungle_temple_1_14.h"
#include "loot_tables/chests/jungle_temple_1_20.h"
#include "loot_tables/chests/jungle_temple_1_21_6.h"
#include "loot_tables/chests/jungle_temple_1_21_9.h"
#include "loot_tables/chests/jungle_temple_1_21_11.h"
#include "loot_tables/chests/jungle_temple_dispenser_1_13.h"
#include "loot_tables/chests/nether_bridge_1_13.h"
#include "loot_tables/chests/nether_bridge_1_20.h"
#include "loot_tables/chests/nether_bridge_1_21_9.h"
#include "loot_tables/chests/pillager_outpost_1_14.h"
#include "loot_tables/chests/pillager_outpost_1_19_2.h"
#include "loot_tables/chests/pillager_outpost_1_20.h"
#include "loot_tables/chests/pillager_outpost_1_21_11.h"
#include "loot_tables/chests/ruined_portal_1_16_1.h"
#include "loot_tables/chests/ruined_portal_1_21_5.h"
#include "loot_tables/chests/shipwreck_map_1_13.h"
#include "loot_tables/chests/shipwreck_map_1_18.h"
#include "loot_tables/chests/shipwreck_map_1_20.h"
#include "loot_tables/chests/shipwreck_map_1_21_11.h"
#include "loot_tables/chests/shipwreck_supply_1_13.h"
#include "loot_tables/chests/shipwreck_supply_1_14.h"
#include "loot_tables/chests/shipwreck_supply_1_17.h"
#include "loot_tables/chests/shipwreck_supply_1_20.h"
#include "loot_tables/chests/shipwreck_supply_1_21_11.h"
#include "loot_tables/chests/shipwreck_treasure_1_13.h"
#include "loot_tables/chests/shipwreck_treasure_1_20.h"
#include "loot_tables/chests/shipwreck_treasure_1_21_11.h"
#include "loot_tables/chests/stronghold_corridor_1_13.h"
#include "loot_tables/chests/stronghold_corridor_1_18.h"
#include "loot_tables/chests/stronghold_corridor_1_20.h"
#include "loot_tables/chests/stronghold_corridor_1_21_6.h"
#include "loot_tables/chests/stronghold_corridor_1_21_9.h"
#include "loot_tables/chests/stronghold_crossing_1_13.h"
#include "loot_tables/chests/stronghold_library_1_13.h"
#include "loot_tables/chests/stronghold_library_1_14.h"
#include "loot_tables/chests/stronghold_library_1_20.h"
#include "loot_tables/chests/stronghold_library_1_21_1.h"
#include "loot_tables/chests/stronghold_library_1_21_11.h"
#include "loot_tables/chests/trial_chambers/reward_1_21_1.h"
#include "loot_tables/chests/trial_chambers/reward_common_1_21_1.h"
#include "loot_tables/chests/trial_chambers/reward_ominous_1_21_1.h"
#include "loot_tables/chests/trial_chambers/reward_ominous_common_1_21_1.h"
#include "loot_tables/chests/trial_chambers/reward_ominous_rare_1_21_1.h"
#include "loot_tables/chests/trial_chambers/reward_ominous_unique_1_21_1.h"
#include "loot_tables/chests/trial_chambers/reward_rare_1_21_1.h"
#include "loot_tables/chests/trial_chambers/reward_unique_1_21_1.h"
#include "loot_tables/chests/underwater_ruin_big_1_13.h"
#include "loot_tables/chests/underwater_ruin_big_1_14.h"
#include "loot_tables/chests/underwater_ruin_big_1_18.h"
#include "loot_tables/chests/underwater_ruin_big_1_21_1.h"
#include "loot_tables/chests/underwater_ruin_big_1_21_11.h"
#include "loot_tables/chests/underwater_ruin_big_26_3.h"
#include "loot_tables/chests/underwater_ruin_small_1_13.h"
#include "loot_tables/chests/underwater_ruin_small_1_18.h"
#include "loot_tables/chests/underwater_ruin_small_1_21_1.h"
#include "loot_tables/chests/underwater_ruin_small_1_21_11.h"
#include "loot_tables/chests/underwater_ruin_small_26_3.h"

int init_loot_table_name(const LootTableContext** context, const char* loot_table, int version) {
    static const struct { const char *loot_table; int (*fun)(const LootTableContext**, int); } data[] = {
        {"barrels/abandoned_camp_barrel", init_abandoned_camp_barrel},
        {"chests/abandoned_camp_common_chest", init_abandoned_camp_common_chest},
        {"chests/abandoned_camp_secret_chest", init_abandoned_camp_secret_chest},
        {"chests/abandoned_mineshaft", init_abandoned_mineshaft},
        {"chests/bastion_bridge", init_bastion_bridge},
        {"chests/bastion_other", init_bastion_other},
        {"chests/buried_treasure", init_buried_treasure},
        {"chests/desert_pyramid", init_desert_pyramid},
        {"chests/end_city_treasure", init_end_city_treasure},
        {"chests/igloo_chest", init_igloo_chest},
        {"chests/jungle_temple", init_jungle_temple},
        {"chests/jungle_temple_dispenser", init_jungle_temple_dispenser},
        {"chests/nether_bridge", init_nether_bridge},
        {"chests/pillager_outpost", init_pillager_outpost},
        {"chests/ruined_portal", init_ruined_portal},
        {"chests/shipwreck_map", init_shipwreck_map},
        {"chests/shipwreck_supply", init_shipwreck_supply},
        {"chests/shipwreck_treasure", init_shipwreck_treasure},
        {"chests/stronghold_corridor", init_stronghold_corridor},
        {"chests/stronghold_crossing", init_stronghold_crossing},
        {"chests/stronghold_library", init_stronghold_library},
        {"chests/trial_chambers/reward", init_reward},
        {"chests/trial_chambers/reward_common", init_reward_common},
        {"chests/trial_chambers/reward_ominous", init_reward_ominous},
        {"chests/trial_chambers/reward_ominous_common", init_reward_ominous_common},
        {"chests/trial_chambers/reward_ominous_rare", init_reward_ominous_rare},
        {"chests/trial_chambers/reward_ominous_unique", init_reward_ominous_unique},
        {"chests/trial_chambers/reward_rare", init_reward_rare},
        {"chests/trial_chambers/reward_unique", init_reward_unique},
        {"chests/underwater_ruin_big", init_underwater_ruin_big},
        {"chests/underwater_ruin_small", init_underwater_ruin_small},
    };
    size_t lo = 0, hi = sizeof(data) / sizeof(*data);
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        int cmp = strcmp(loot_table, data[mid].loot_table);
        if (cmp == 0) {
            return data[mid].fun(context, version);
        }
        if (cmp < 0) {
            hi = mid;
        } else {
            lo = mid + 1;
        }
    }
    fprintf(stderr, "ERR init_loot_table_name: unsupported loot_table %s\n", loot_table);
    *context = NULL;
    return 0;
}

int init_abandoned_camp_barrel(const LootTableContext** context, int version) {
    *context = init_abandoned_camp_barrel_26_3();
    return version >= MC_26_3;
}

int init_abandoned_camp_common_chest(const LootTableContext** context, int version) {
    *context = init_abandoned_camp_common_chest_26_3();
    return version >= MC_26_3;
}

int init_abandoned_camp_secret_chest(const LootTableContext** context, int version) {
    *context = init_abandoned_camp_secret_chest_26_3();
    return version >= MC_26_3;
}

int init_abandoned_mineshaft(const LootTableContext** context, int version) {
    if (version < MC_1_17) *context = init_abandoned_mineshaft_1_13();
    else if (version < MC_1_21_1) *context = init_abandoned_mineshaft_1_17();
    else if (version < MC_26_2) *context = init_abandoned_mineshaft_1_21_1();
    else *context = init_abandoned_mineshaft_26_2();
    return version > MC_1_12;
}

int init_bastion_bridge(const LootTableContext** context, int version) {
    if (version < MC_1_16_5) *context = init_bastion_bridge_1_16_1();
    else if (version < MC_1_20) *context = init_bastion_bridge_1_16_5();
    else *context = init_bastion_bridge_1_20();
    return version > MC_1_15;
}

int init_bastion_other(const LootTableContext** context, int version) {
    if (version < MC_1_16_5) *context = init_bastion_other_1_16_1();
    else if (version < MC_1_20) *context = init_bastion_other_1_16_5();
    else if (version < MC_1_21_1) *context = init_bastion_other_1_20();
    else if (version < MC_1_21_9) *context = init_bastion_other_1_21_1();
    else *context = init_bastion_other_1_21_9();
    return version > MC_1_15;
}

int init_buried_treasure(const LootTableContext** context, int version) {
    if (version < MC_1_18) *context = init_buried_treasure_1_13();
    else if (version < MC_1_21_11) *context = init_buried_treasure_1_18();
    else *context = init_buried_treasure_1_21_11();
    return version > MC_1_12;
}

int init_desert_pyramid(const LootTableContext** context, int version) {
    if (version < MC_1_20) *context = init_desert_pyramid_1_13();
    else if (version < MC_1_21_6) *context = init_desert_pyramid_1_20();
    else if (version < MC_1_21_9) *context = init_desert_pyramid_1_21_6();
    else if (version < MC_1_21_11) *context = init_desert_pyramid_1_21_9();
    else *context = init_desert_pyramid_1_21_11();
    return version > MC_1_12;
}

int init_end_city_treasure(const LootTableContext** context, int version) {
    if (version < MC_1_20) *context = init_end_city_treasure_1_13();
    else if (version < MC_1_21_9) *context = init_end_city_treasure_1_20();
    else if (version < MC_1_21_11) *context = init_end_city_treasure_1_21_9();
    else *context = init_end_city_treasure_1_21_11();
    return version > MC_1_12;
}

int init_igloo_chest(const LootTableContext** context, int version) {
    if (version < MC_26_4) *context = init_igloo_chest_1_13();
    else *context = init_igloo_chest_26_4();
    return version > MC_1_12;
}

int init_jungle_temple(const LootTableContext** context, int version) {
    if (version < MC_1_14) *context = init_jungle_temple_1_13();
    else if (version < MC_1_20) *context = init_jungle_temple_1_14();
    else if (version < MC_1_21_6) *context = init_jungle_temple_1_20();
    else if (version < MC_1_21_9) *context = init_jungle_temple_1_21_6();
    else if (version < MC_1_21_11) *context = init_jungle_temple_1_21_9();
    else *context = init_jungle_temple_1_21_11();
    return version > MC_1_12;
}

int init_jungle_temple_dispenser(const LootTableContext** context, int version) {
    *context = init_jungle_temple_dispenser_1_13();
    return version > MC_1_12;
}

int init_nether_bridge(const LootTableContext** context, int version) {
    if (version < MC_1_20) *context = init_nether_bridge_1_13();
    else if (version < MC_1_21_9) *context = init_nether_bridge_1_20();
    else *context = init_nether_bridge_1_21_9();
    return version > MC_1_12;
}

int init_pillager_outpost(const LootTableContext** context, int version) {
    if (version < MC_1_19_2) *context = init_pillager_outpost_1_14();
    else if (version < MC_1_20) *context = init_pillager_outpost_1_19_2();
    else if (version < MC_1_21_9) *context = init_pillager_outpost_1_20();
    else *context = init_pillager_outpost_1_21_11();
    return version > MC_1_13;
}

int init_ruined_portal(const LootTableContext** context, int version) {
    if (version < MC_1_21_5) *context = init_ruined_portal_1_16_1();
    else *context = init_ruined_portal_1_21_5();
    return version > MC_1_15;
}

int init_shipwreck_map(const LootTableContext** context, int version) {
    if (version < MC_1_18) *context = init_shipwreck_map_1_13();
    else if (version < MC_1_20) *context = init_shipwreck_map_1_18();
    else if (version < MC_1_21_11) *context = init_shipwreck_map_1_20();
    else *context = init_shipwreck_map_1_21_11();
    return version > MC_1_12;
}

int init_shipwreck_supply(const LootTableContext** context, int version) {
    if (version < MC_1_14) *context = init_shipwreck_supply_1_13();
    else if (version < MC_1_17) *context = init_shipwreck_supply_1_14();
    else if (version < MC_1_20) *context = init_shipwreck_supply_1_17();
    else if (version < MC_1_21_11) *context = init_shipwreck_supply_1_20();
    else *context = init_shipwreck_supply_1_21_11();
    return version > MC_1_12;
}

int init_shipwreck_treasure(const LootTableContext** context, int version) {
    if (version < MC_1_20) *context = init_shipwreck_treasure_1_13();
    else if (version < MC_1_21_11) *context = init_shipwreck_treasure_1_20();
    else *context = init_shipwreck_treasure_1_21_11();
    return version > MC_1_12;
}

int init_stronghold_corridor(const LootTableContext** context, int version) {
    if (version < MC_1_18) *context = init_stronghold_corridor_1_13();
    else if (version < MC_1_20) *context = init_stronghold_corridor_1_18();
    else if (version < MC_1_21_6) *context = init_stronghold_corridor_1_20();
    else if (version < MC_1_21_9) *context = init_stronghold_corridor_1_21_6();
    else *context = init_stronghold_corridor_1_21_9();
    return version > MC_1_12;
}

int init_stronghold_crossing(const LootTableContext** context, int version) {
    *context = init_stronghold_crossing_1_13();
    return version > MC_1_12;
}

int init_stronghold_library(const LootTableContext** context, int version) {
    if (version < MC_1_14) *context = init_stronghold_library_1_13();
    else if (version < MC_1_20) *context = init_stronghold_library_1_14();
    else if (version < MC_1_21_1) *context = init_stronghold_library_1_20();
    else if (version < MC_1_21_11) *context = init_stronghold_library_1_21_1();
    else *context = init_stronghold_library_1_21_11();
    return version > MC_1_12;
}

int init_reward(const LootTableContext** context, int version) {
    *context = init_reward_1_21_1();
    return version > MC_1_20;
}

int init_reward_common(const LootTableContext** context, int version) {
    *context = init_reward_common_1_21_1();
    return version > MC_1_20;
}

int init_reward_ominous(const LootTableContext** context, int version) {
    *context = init_reward_ominous_1_21_1();
    return version > MC_1_20;
}

int init_reward_ominous_common(const LootTableContext** context, int version) {
    *context = init_reward_ominous_common_1_21_1();
    return version > MC_1_20;
}

int init_reward_ominous_rare(const LootTableContext** context, int version) {
    *context = init_reward_ominous_rare_1_21_1();
    return version > MC_1_20;
}

int init_reward_ominous_unique(const LootTableContext** context, int version) {
    *context = init_reward_ominous_unique_1_21_1();
    return version > MC_1_20;
}

int init_reward_rare(const LootTableContext** context, int version) {
    *context = init_reward_rare_1_21_1();
    return version > MC_1_20;
}

int init_reward_unique(const LootTableContext** context, int version) {
    *context = init_reward_unique_1_21_1();
    return version > MC_1_20;
}

int init_underwater_ruin_big(const LootTableContext** context, int version) {
    if (version < MC_1_14) *context = init_underwater_ruin_big_1_13();
    else if (version < MC_1_18) *context = init_underwater_ruin_big_1_14();
    else if (version < MC_1_21_1) *context = init_underwater_ruin_big_1_18();
    else if (version < MC_1_21_11) *context = init_underwater_ruin_big_1_21_1();
    else if (version < MC_26_3) *context = init_underwater_ruin_big_1_21_11();
    else *context = init_underwater_ruin_big_26_3();
    return version > MC_1_12;
}

int init_underwater_ruin_small(const LootTableContext** context, int version) {
    if (version < MC_1_18) *context = init_underwater_ruin_small_1_13();
    else if (version < MC_1_21_1) *context = init_underwater_ruin_small_1_18();
    else if (version < MC_1_21_11) *context = init_underwater_ruin_small_1_21_1();
    else if (version < MC_26_3) *context = init_underwater_ruin_small_1_21_11();
    else *context = init_underwater_ruin_small_26_3();
    return version > MC_1_12;
}
