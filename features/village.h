#ifndef VILLAGE_H_
#define VILLAGE_H_

#include "../finders.h"

#ifdef __cplusplus
extern "C" {
#endif

enum {
    VILLAGE_WELL,
    VILLAGE_PATH,
    VILLAGE_HOUSE_4_GARDEN,
    VILLAGE_CHURCH,
    VILLAGE_HOUSE_1,
    VILLAGE_WOOD_HUT,
    VILLAGE_HALL,
    VILLAGE_FIELD_1,
    VILLAGE_FIELD_2,
    VILLAGE_HOUSE_2, ///< blacksmith
    VILLAGE_HOUSE_3,
    VILLAGE_TORCH,
    VILLAGE_PIECE_COUNT,
    VILLAGE_PIECES_MAX = 64 ///< estimate
};

/// Generate pre-1.14 village pieces. The output array must hold at least
/// VILLAGE_PIECES_MAX entries. Further appends are ignored once this limit
/// is reached. Returns the generated number of pieces, zero upon failure,
/// or -1 for unsupported versions.
///
/// For versions before 1.10, the generator must be initialized. For versions
/// after, it suffices to only populate the fields mc and seed. For all
/// pieces, the Y coordinate is set to 64.
///
/// \param[out] list output pieces list
/// \param[in] g the generator
/// \param chunkX,chunkZ the chunk coordinates
/// \return the number of pieces generated, zero upon failure, or -1 for
///         unsupported versions
int getVillagePieces(Piece *list, const Generator *g, int chunkX, int chunkZ);

STRUCT(VillageItemStack) {
    int type, count;
};

/// Generate the blacksmith inventory for 1.1 through 1.13. The output must hold
/// 27 entries. Before 1.1, in unsupported versions, or without a blacksmith,
/// all entries are empty (ITEM_AIR, 0).
///
/// Before 1.9, entries correspond to chest slots, including overwritten rolls.
/// From 1.9, unsplit rolls are returned in generation order at the start of the
/// array, the remaining entries are empty. No inventory shuffling is performed.
///
/// Assumes no earlier structures consumed the population RNG before 1.13.
///
/// \param[in] list the pieces from getVillagePieces
/// \param count the piece count
/// \param mc the Minecraft version
/// \param seed the world seed (lower 48 bits suffices)
/// \param[out] inventory the chest inventory
/// \return 0 on error
int getVillageBlacksmithInventory(const Piece *list, int count, int mc, uint64_t seed, VillageItemStack inventory[27]);

#ifdef __cplusplus
}
#endif

#endif // VILLAGE_H_
