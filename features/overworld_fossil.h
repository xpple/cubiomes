#ifndef OVERWORLD_FOSSIL_
#define OVERWORLD_FOSSIL_

#include "../finders.h"

#ifdef __cplusplus
extern "C" {
#endif

enum {
    Diamond_Fossil,
    Coal_Fossil,
};

STRUCT(FossilVariant) {
    Pos3 pos;
    uint8_t type, rot, fossilIndex;
    uint8_t sx, sy, sz;
    int16_t numOreBlocks; ///< -1 when unknown (1.13-1.15)
};

/// Get the fossil salt.
///
/// @param type the fossil type
/// @param mc the Minecraft version
/// @param biome for 1.16-1.17 the biome at quart (4*cx+2, 2, 4*cz+2), otherwise ignored
/// @param[out] ssconf the salt config
/// @return zero if unsupported
int getOverworldFossilSalt(int type, int mc, int biome, StructureSaltConfig *ssconf);

/// Check whether an Overworld fossil can generate in the given chunk. If so,
/// the fossil variant struct will be populated. In 1.13-1.15 the written
/// position is the chunk origin at Y=0, since the template and offsets use a
/// shared world RNG.
///
/// numOreBlocks counts all coal/diamond blocks placed from the overlay.
///
/// Carvers and other features are unaccounted for.
///
/// @param cx,cz the chunk coordinates
/// @param type the fossil type
/// @param tn the terrain noise
/// @param ssconf the fossil salt config
/// @param[out] variant the fossil variant
/// @return nonzero if viable
int isViableOverworldFossil(int cx, int cz, int type, const TerrainNoise *tn, StructureSaltConfig ssconf, FossilVariant *variant);

#ifdef __cplusplus
}
#endif

#endif
