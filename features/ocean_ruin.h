#ifndef OCEAN_RUIN_H_
#define OCEAN_RUIN_H_

#include "../finders.h"

#ifdef __cplusplus
extern "C" {
#endif

enum {
    OR_WARM_1 = 0,
    OR_WARM_2,
    OR_WARM_3,
    OR_WARM_4,
    OR_WARM_5,
    OR_WARM_6,
    OR_WARM_7,
    OR_WARM_8,
    OR_BRICK_1,
    OR_CRACKED_1,
    OR_MOSSY_1,
    OR_BRICK_2,
    OR_CRACKED_2,
    OR_MOSSY_2,
    OR_BRICK_3,
    OR_CRACKED_3,
    OR_MOSSY_3,
    OR_BRICK_4,
    OR_CRACKED_4,
    OR_MOSSY_4,
    OR_BRICK_5,
    OR_CRACKED_5,
    OR_MOSSY_5,
    OR_BRICK_6,
    OR_CRACKED_6,
    OR_MOSSY_6,
    OR_BRICK_7,
    OR_CRACKED_7,
    OR_MOSSY_7,
    OR_BRICK_8,
    OR_CRACKED_8,
    OR_MOSSY_8,
    OR_BIG_WARM_4,
    OR_BIG_WARM_5,
    OR_BIG_WARM_6,
    OR_BIG_WARM_7,
    OR_BIG_BRICK_1,
    OR_BIG_CRACKED_1,
    OR_BIG_MOSSY_1,
    OR_BIG_BRICK_2,
    OR_BIG_CRACKED_2,
    OR_BIG_MOSSY_2,
    OR_BIG_BRICK_3,
    OR_BIG_CRACKED_3,
    OR_BIG_MOSSY_3,
    OR_BIG_BRICK_8,
    OR_BIG_CRACKED_8,
    OR_BIG_MOSSY_8,
    OR_PIECE_COUNT,
    OR_MAX_PIECES = 3 * (1 + 8), ///< one main ruin and up to eight cluster ruins
};

/// Generate ocean ruin pieces. Chest positions and loot tables are included, but
/// not loot seeds. Use getOceanRuinLoot to resolve them. Note that pieces may
/// overwrite each other.
///
/// Y coordinates are relative, exact terrain height is not computed.
///
/// @param[out] list the output list of pieces
/// @param n the maximum number of pieces to generate
/// @param[in] sv the structure variant, used to distinguish warm/cold ruins
/// @param mc the Minecraft version
/// @param seed the world seed
/// @param posX,posZ the block coordinates as yielded by getStructurePos
/// @return the number of pieces, or -1 on error
int getOceanRuinPieces(Piece *list, int n, const StructureVariant *sv, int mc, uint64_t seed, int posX, int posZ);

/// Generate ocean ruin pieces and assign loot seeds. All pieces are retained,
/// but only the last chest at each X/Z position retains chest information.
///
/// @param[out] list the output list of pieces
/// @param n the maximum number of pieces to generate
/// @param ssconf the salt config, use getStructureSaltConfig to obtain it
/// @param[in] sv the structure variant, used to distinguish warm/cold ruins
/// @param mc the Minecraft version
/// @param seed the world seed
/// @param posX,posZ the block coordinates as yielded by getStructurePos
/// @return the number of pieces, or -1 on error
int getOceanRuinLoot(Piece *list, int n, StructureSaltConfig ssconf, const StructureVariant *sv, int mc, uint64_t seed, int posX, int posZ);

#ifdef __cplusplus
}
#endif

#endif // OCEAN_RUIN_H_
