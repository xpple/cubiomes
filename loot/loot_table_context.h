#ifndef _LOOT_TABLE_CONTEXT_H
#define _LOOT_TABLE_CONTEXT_H

#include <stdint.h>

#include "loot_functions.h"


// ---------------------------------------------------------

enum GenerationMode {
    GENERATE_NATURAL = 0,
    GENERATE_INDEXED = 1,
    GENERATE_AGGREGATED = 2,
    SKIP_ENCHANTMENTS = 4,
    STOP_AT_PREDICATE_MATCH = 8
};
typedef enum GenerationMode GenerationMode;

typedef struct LootPool LootPool;
struct LootPool {
    // conditions
    int pool_condition_count;
    LootItemCondition* conditions;

    int min_rolls;
    int max_rolls;
    /// roll count choice function
    RollCountFunction roll_count_function;

    /// combined weight of the entries
    int total_weight;
    /// precomputed loot array, which maps possible rng ouputs
    /// to indices of loot entries they correspond to
    int* precomputed_loot;

    // loot entry arrays
    int entry_count;
    int* entry_to_item;          ///< entryID -> context itemID
    int* entry_conditions_index; ///< entryID -> ID of first loot condition in conditions array
    int* entry_conditions_count; ///< entryID -> number of conditions applied to the item
    int* entry_functions_index;  ///< entryID -> ID of first loot function in functions array
    int* entry_functions_count;  ///< entryID -> number of functions applied to the item

    /// loot function array, containing all the extra processors that get applied to the item
    LootFunction* loot_functions;
};

typedef struct LootTableContext LootTableContext;
struct LootTableContext {
    // data defining the loot table, immutable after initialization
    int version;
    int item_count;    ///< how many different items can this loot table generate
    char** item_names; ///< names of the different items
    int* global_item_ids; ///< consistent item ids

    int pool_count;
    LootPool* loot_pools;

    int unresolved_subtable_count;      ///< how many subtables are missing
    char* unresolved_subtable_names[8]; ///< names of the unresolved subtables (future-safe max size)

    int subtable_count;        ///< how many subtables the loot table has
    int* subtable_pool_offset; ///< subtable index to index of first loot pool
    int* subtable_pool_count;  ///< subtable index to how many pools it has
};

typedef struct LootTableState LootTableState;
struct LootTableState {
    RandomSource prng_state;
    int generated_item_count;
    ItemStack generated_items[27];
};

// ---------------------------------------------------------
// loot generation functions

void set_loot_prng_type(LootTableState* state, int type);
void set_loot_seed(LootTableState* state, uint64_t seed);
void set_internal_loot_seed(LootTableState* state, RandomState internal_seed);

int get_item_id(const LootTableContext* context, const char* item_name);
int get_global_item_id(const LootTableContext* context, int item_id);
const char* get_item_name(const LootTableContext* context, int item_id);
int has_item(const LootTableContext* context, int global_item_id);

/// Generates loot using state's current random state, replacing its previous
/// output in generated_items and generated_item_count. Initialize the random
/// type and seed before generation. Item ids are local to the context.
/// \param[in] context initialized loot table context, shareable between threads
/// \param[in,out] state random state and output, private to each thread
void generate_loot(const LootTableContext* context, LootTableState* state);

#endif // _LOOT_TABLE_CONTEXT_H
