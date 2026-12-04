#ifndef LOOT_TABLES_H
#define LOOT_TABLES_H

#include "loot_table_context.h"

/// Selects a built-in loot table by name, e.g. "chests/buried_treasure", for
/// the given Minecraft version. The returned context is shared static storage
/// and must not be passed to `free_loot_table`. Initialize before sharing between
/// threads, and use a separate, seeded LootTableState for each thread.
/// \param[out] context pointer receiving the selected context
/// \param[in] loot_table loot table name without the "minecraft:" prefix
/// \param version Minecraft version
/// \return nonzero if the table and version are supported
int init_loot_table_name(const LootTableContext** context, const char* loot_table, int version);

int init_abandoned_camp_barrel(const LootTableContext** context, int version);
int init_abandoned_camp_common_chest(const LootTableContext** context, int version);
int init_abandoned_camp_secret_chest(const LootTableContext** context, int version);
int init_abandoned_mineshaft(const LootTableContext** context, int version);
int init_bastion_bridge(const LootTableContext** context, int version);
int init_bastion_other(const LootTableContext** context, int version);
int init_buried_treasure(const LootTableContext** context, int version);
int init_desert_pyramid(const LootTableContext** context, int version);
int init_end_city_treasure(const LootTableContext ** context, int version);
int init_igloo_chest(const LootTableContext** context, int version);
int init_jungle_temple(const LootTableContext** context, int version);
int init_jungle_temple_dispenser(const LootTableContext** context, int version);
int init_nether_bridge(const LootTableContext** context, int version);
int init_pillager_outpost(const LootTableContext** context, int version);
int init_ruined_portal(const LootTableContext** context, int version);
int init_shipwreck_map(const LootTableContext** context, int version);
int init_shipwreck_supply(const LootTableContext** context, int version);
int init_shipwreck_treasure(const LootTableContext** context, int version);
int init_stronghold_corridor(const LootTableContext** context, int version);
int init_stronghold_crossing(const LootTableContext** context, int version);
int init_stronghold_library(const LootTableContext** context, int version);
int init_reward(const LootTableContext** context, int version);
int init_reward_common(const LootTableContext** context, int version);
int init_reward_ominous(const LootTableContext** context, int version);
int init_reward_ominous_common(const LootTableContext** context, int version);
int init_reward_ominous_rare(const LootTableContext** context, int version);
int init_reward_ominous_unique(const LootTableContext** context, int version);
int init_reward_rare(const LootTableContext** context, int version);
int init_reward_unique(const LootTableContext** context, int version);
int init_underwater_ruin_big(const LootTableContext** context, int version);
int init_underwater_ruin_small(const LootTableContext** context, int version);

#endif //LOOT_TABLES_H
