#ifndef FINDERS_H_
#define FINDERS_H_


#include "terrainnoise.h"


#ifdef __cplusplus
extern "C"
{
#endif

#ifdef MASK48
#undef MASK48
#endif
#define MASK48 (((int64_t)1 << 48) - 1)

enum StructureType
{
    Feature, ///< for locations of temple generation attempts pre 1.13
    Desert_Pyramid,
    Jungle_Temple, Jungle_Pyramid = Jungle_Temple,
    Swamp_Hut,
    Igloo,
    Village,
    Ocean_Ruin,
    Shipwreck,
    Monument,
    Mansion,
    Outpost,
    Ruined_Portal,
    Ruined_Portal_N,
    Ancient_City,
    Treasure,
    Mineshaft,
    Desert_Well,
    Geode,
    Fortress,
    Bastion,
    Nether_Fossil,
    End_City,
    End_Gateway,
    End_Island,
    Trail_Ruins,
    Trial_Chambers,
    Abandoned_Camp,
    Stronghold, ///< not like the other structures, but nice to have a constant for it
    FEATURE_NUM
};


/// \struct StructureConfig
/// use getStructureConfig() for the version specific structure configuration
STRUCT(StructureConfig)
{
    int32_t salt;
    int8_t  regionSize;
    int8_t  chunkRange;
    uint8_t structType;
    int8_t  dim;
    float   rarity;
};

STRUCT(StructureSaltConfig) {
    int32_t generationStep;
    int32_t decoratorIndex;
};


STRUCT(Pos)  { int x, z; };
STRUCT(Pos3) { int x, y, z; };

static inline void orientBox(Pos3 pos, Pos3 offset, Pos3 size, int facing, Pos3 *b0, Pos3 *b1) {
    *b0 = pos, *b1 = pos;
    Pos3 d0 = offset, d1 = size;
    b0->y += d0.y;
    b1->y += d0.y+d1.y-1;

    switch (facing) {
    case 0: // 0, north
        b0->x += d0.x;       b0->z += d0.z-d1.z+1;
        b1->x += d0.x+d1.x-1;  b1->z += d0.z;
        break;
    case 1: // 90, east
        b0->x += d0.z;       b0->z += d0.x;
        b1->x += d0.z+d1.z-1;  b1->z += d0.x+d1.x-1;
        break;
    case 2: // 180, south
        b0->x += d0.x;       b0->z += d0.z;
        b1->x += d0.x+d1.x-1;  b1->z += d0.z+d1.z-1;
        break;
    case 3: // 270, west
        b0->x += d0.z-d1.z+1;  b0->z += d0.x;
        b1->x += d0.z;       b1->z += d0.x+d1.x-1;
        break;
    default: UNREACHABLE();
    }
}

ATTR(always_inline)
static inline int hasIntersection(Pos3 bmin0, Pos3 bmax0, Pos3 bmin1, Pos3 bmax1) {
    return bmax0.x >= bmin1.x && bmin0.x <= bmax1.x &&
           bmax0.z >= bmin1.z && bmin0.z <= bmax1.z &&
           bmax0.y >= bmin1.y && bmin0.y <= bmax1.y;
}

STRUCT(Pos3List)
{
    Pos3* pos3s;
    int capacity;
    int size;
};

/// Initializes a caller-owned list and allocates its backing array. Release the
/// backing array with `freePos3List`.
///
/// \param[out] list list struct to initialize
/// \param initialCapacity initial number of Pos3 slots
void createPos3List(Pos3List* list, int initialCapacity);

/// Appends to a list, growing its backing array as needed.
void appendPos3List(Pos3List* list, Pos3 pos3);

/// Frees a list's backing array and resets its fields to zero/NULL.
void freePos3List(Pos3List* list);

STRUCT(StrongholdIter)
{
    Pos pos;        ///< accurate location of current stronghold
    Pos nextapprox; ///< approxmimate location (+/-112 blocks) of next stronghold
    int index;      ///< stronghold index counter
    int ringnum;    ///< ring number for index
    int ringmax;    ///< max index within ring
    int ringidx;    ///< index within ring
    double angle;   ///< next angle within ring
    double dist;    ///< next distance from origin (in chunks)
    uint64_t rnds;  ///< random number seed (48 bit)
    int mc;         ///< minecraft version
};


STRUCT(StructureVariant)
{
    uint8_t abandoned;      ///< is zombie village
    uint8_t giant;          ///< giant portal variant
    uint8_t underground;    ///< underground portal
    uint8_t airpocket;      ///< portal with air pocket
    uint8_t basement;       ///< igloo with basement
    uint8_t cracked;        ///< geode with crack
    uint8_t size;           ///< geode size | igloo middel pieces
    uint8_t start;          ///< starting piece index
    short   biome;          ///< biome variant
    uint8_t rotation;       ///< 0:0, 1:cw90, 2:cw180, 3:cw270=ccw90
    uint8_t mirror;
    int16_t x, y, z;
    int16_t sx, sy, sz;
};

STRUCT(Piece)
{
    const char *name;         ///< structure piece name
    Pos3 pos, bb0, bb1;       ///< position and bounding box limits
    uint8_t rot;              ///< rotation
    int8_t depth;
    int8_t type;
    int chestCount;
    Pos chestPoses[4];        ///< assume a maximum of four chests
    uint64_t lootSeeds[4];
    const char* lootTables[4];
    int additionalData;
    Piece *next;
};

STRUCT(EndIsland)
{
    int x, y, z;
    int r;
};

enum
{
    BF_APPROX       = 0x01, ///< enabled aggresive filtering, trading accuracy
    BF_FORCED_OCEAN = FORCE_OCEAN_VARIANTS,
};
STRUCT(BiomeFilter)
{
    // bitfields for biomes required at their respecive layers
    uint64_t tempsToFind; ///< Special (1:1024)
    uint64_t otempToFind; ///< OceanTemp (1:256)
    uint64_t majorToFind; ///< Biome (1:256)
    uint64_t edgesToFind; ///< Edge (1:64) [mod64: as special case for bamboo]
    // bitfields for biomes to find at RareBiome(1:64), Shore(1:16) and Mix(1:4)
    // layers for (biomeID < 64) and modified (biomeID >= 128 && biomeID < 192)
    uint64_t raresToFind, raresToFindM;
    uint64_t shoreToFind, shoreToFindM;
    uint64_t riverToFind, riverToFindM;
    uint64_t oceanToFind; ///< all required ocean types

    int specialCnt; ///< number of special temperature categories required

    uint32_t flags;

    // the biome exclusion aborts generation when the area contains no biomes
    // that can generate the excluded biomes
    uint64_t tempsToExcl;
    uint64_t majorToExcl;
    uint64_t edgesToExcl;
    uint64_t raresToExcl, raresToExclM;
    uint64_t shoreToExcl, shoreToExclM;
    uint64_t riverToExcl, riverToExclM;

    uint64_t biomeToExcl, biomeToExclM;
    uint64_t biomeToFind, biomeToFindM;
    uint64_t biomeToPick, biomeToPickM;
};

/***************************** Structure Positions *****************************
 *
 *  For most structure positions, Minecraft divides the world into a grid of
 *  regions (usually 32x32 chunks) and performs one generation attempt
 *  somewhere in each region. The position of this attempt is governed by the
 *  structure type, the region coordiates and the lower 48-bits of the world
 *  seed. The remaining top 16 bits do not influence structure positions.
 *  The dependency on the region coordinates is linear for both the X and Z
 *  directions, which means that the positions of most structures in a world
 *  can be translated by applying the following transformation to a seed:
 *
 *  seed2 = seed1 - dregX * 341873128712 - dregZ * 132897987541;
 *
 *  Here seed1 and seed2 have the same structure positioning, but moved by a
 *  region offset of (dregX,dregZ).
 *
 *  Another property of note is that seed1 at region (0,0) is simply the world
 *  seed plus a constant that is specific to the stucture type (its salt). This
 *  means that some structure types share quad-bases which are just offset by
 *  their respective salt differences.
 */

//==============================================================================
// Moving Structures
//==============================================================================

/// Transposes a base seed such that structures are moved by the specified region
/// vector, (regX, regZ).
static inline uint64_t moveStructure(uint64_t baseSeed, int regX, int regZ)
{
    return (baseSeed - regX*341873128712 - regZ*132897987541) & 0xffffffffffff;
}


//==============================================================================
// Finding Structure Positions
//==============================================================================

/// Always returns vanilla structure config. Use setStructureConfigProvider
/// and getStructureConfig for customisability.
int getStructureConfig_default(int structureType, int mc, StructureConfig *sconf);

typedef int (*StructureConfigProvider)(int structureType, int mc, StructureConfig *sconf);

/// The library can be configured to use a custom internal getter for structure
/// configurations. However, note this is experimental and not all structure
/// configs may work. (Ideally only change structure salts.)
///
/// Passing NULL resets the provider.
void setStructureConfigProvider(StructureConfigProvider fn);

/// Selects the structure configuration for a given version.
///
/// \return zero upon failure (e.g. version does not support structure type).
int getStructureConfig(int structureType, int mc, StructureConfig *sconf);

/// Get the structure salt config (step and index) for a given feature. Currently
/// only supports those features for which loot is supported.
///
/// \param structureType the structure type to get the config for
/// \param mc the Minecraft version
/// \param biome the biome variant as returned by getVariant, or in <1.18 the biome itself
/// \param ssconf the output config
/// \return zero upon failure (version is below 1.13, or structure does not exist in that version).
int getStructureSaltConfig(int structureType, int mc, int biome, StructureSaltConfig *ssconf);

/// Finds the block position of the structure generation attempt in a given
/// region. You can use isViableStructurePos() to test if the necessary biome
/// requirements are met for the structure to actually generate at that position.
/// Some structure types may fail to produce a valid position in the given
/// region regardless of biomes, in which case the function returns zero.
///
/// \param structureType structure type
/// \param mc minecraft version
/// \param seed world seed (only the lower 48-bits are relevant, except for 1.18+ decorators)
/// \param regX,regZ region coordinates (the region size depends on type)
/// \param pos output block position
///
/// \return zero if the position is invalid, or non-zero otherwise.
int getStructurePos(int structureType, int mc, uint64_t seed, int regX, int regZ, Pos *pos);

/// The inline functions below get the generation attempt position given a
/// structure configuration. Most small structures use the getFeature..
/// variants, which have a uniform distribution, while large structures
/// (monuments and mansions) have a triangular distribution.
static inline ATTR(const)
Pos getFeaturePos(StructureConfig config, uint64_t seed, int regX, int regZ);

static inline ATTR(const)
Pos getFeatureChunkInRegion(StructureConfig config, uint64_t seed, int regX, int regZ);

static inline ATTR(const)
Pos getLargeStructurePos(StructureConfig config, uint64_t seed, int regX, int regZ);

static inline ATTR(const)
Pos getLargeStructureChunkInRegion(StructureConfig config, uint64_t seed, int regX, int regZ);

/// Checks a chunk area, starting at (cx0, cz0) and ending at (cx1, cz1) for
/// Mineshaft positions. If not NULL, positions are written to the buffer
/// 'out' up to a maximum number of 'nout'. The return value is the number of
/// chunks with Mineshafts in the area.
int getMineshafts(int mc, uint64_t seed, int cx0, int cz0, int cx1, int cz1, Pos *out, int nout);

void setAttemptSeed(uint64_t *s, int cx, int cz);

/// Gets the population seed for a chunk. The position (x, z) is the chunk
/// origin in block coordinates: (chunkX << 4, chunkZ << 4).
uint64_t getPopulationSeed(int mc, uint64_t ws, int x, int z);

/// not exactly a structure
ATTR(const)
int isSlimeChunk(uint64_t seed, int chunkX, int chunkZ);

/// Finds the position and size of the small end islands in a given chunk.
/// \return the number of end islands found.
int getEndIslands(EndIsland islands[2], int mc, uint64_t seed, int chunkX, int chunkZ);

/// Finds the small end islands in the given area and updates the existing
/// height map, y, accordingly. Note that values in the y-map can only increase
/// using this.
int mapEndIslandHeight(float *y, const EndNoise *en, uint64_t seed,
    int x, int z, int w, int h, int scale);

/// Checks if the given chunk contains no blocks. This included a check for
/// small end islands.
int isEndChunkEmpty(const EndNoise *en, const SurfaceNoise *sn, uint64_t seed,
    int chunkX, int chunkZ);

//==============================================================================
// Finding Strongholds and Spawn
//==============================================================================

/// Finds the approximate location of the first stronghold (+/-112 blocks),
/// which can be determined from the lower 48 bits of the world seed without
/// biome checks. If 'sh' is not NULL, it will be initialized for iteration
/// using nextStronghold() to get the accurate stronghold locations, as well as
/// the subsequent approximate stronghold positions.
///
/// \param sh stronghold iterator to be initialized (nullable)
/// \param mc minecraft version
/// \param s48 world seed (only 48-bit are relevant)
///
/// \return the approximate block position of the first stronghold.
Pos initFirstStronghold(StrongholdIter *sh, int mc, uint64_t s48);

/// Performs the biome checks for the stronghold iterator and finds its accurate
/// location, as well as the approximate location of the next stronghold.
///
/// \param sh stronghold iteration state, holding position info
/// \param g generator, should be initialized for Overworld generation,
///          for version 1.19.3+ the generator may be left NULL to iterate
///          over the approximate locations without biome check
///
/// \return the number of further strongholds after this one.
int nextStronghold(StrongholdIter *sh, const Generator *g);


/// Finds the approximate spawn point in the world.
/// The random state 'rng' output can be NULL to ignore.
Pos estimateSpawn(const Generator *g, uint64_t *rng);

/// Finds the spawn point in the world.
/// Warning: Slow, and may be inaccurate because the world spawn depends on
/// grass blocks!
Pos getSpawn(const Generator *g);


enum Blocks {
    ANCIENT_DEBRIS,
    ANDESITE,
    BASALT,
    BLACKSTONE,
    CLAY,
    COAL_ORE,
    COPPER_ORE,
    DEEPSLATE,
    DIAMOND_ORE,
    DIORITE,
    DIRT,
    EMERALD_ORE,
    GOLD_ORE,
    GRANITE,
    GRAVEL,
    INFESTED_STONE,
    IRON_ORE,
    LAPIS_ORE,
    MAGMA_BLOCK,
    NETHERRACK,
    NETHER_GOLD_ORE,
    NETHER_QUARTZ_ORE,
    RAW_COPPER_BLOCK,
    RAW_IRON_BLOCK,
    REDSTONE_ORE,
    SOUL_SAND,
    STONE,
    TUFF,
    CALCITE,
    PACKED_ICE,
    BLOCK_NUM,
};

enum OreVeins {
    CopperVein,
    IronVein,
};

STRUCT(OreVeinConfig)
{
    uint32_t oreBlock;
    uint32_t rawOreBlock;
    uint32_t fillerBlock;
    int32_t  minY;
    int32_t  maxY;
};

STRUCT(OreVeinParameters)
{
    PerlinNoise oct[2*4];
    DoublePerlinNoise oreVeininess;
    DoublePerlinNoise oreVeinA;
    DoublePerlinNoise oreVeinB;
    DoublePerlinNoise oreGap;
    Xoroshiro         posRandom;
};

/// Initializes noise for the large copper and iron veins using the world seed.
/// \return zero if the version is older than 1.18, or 1 upon success
int initOreVeinNoise(OreVeinParameters *params, uint64_t ws, int mc);

/// Gets the ore vein block at the given block coordinates. Initialize `params`
/// with `initOreVeinNoise`.
/// \return a `Blocks` id (ore, raw ore, or filler), or -1 for no vein block
int32_t getOreVeinBlockAt(int x, int y, int z, OreVeinParameters* params);

//==============================================================================
// Random providers
//==============================================================================

static inline int providerUniformIntBetween(uint64_t* rnd, int minInclusive, int maxInclusive, int unused_) {
    (void)(unused_);
    if (minInclusive > maxInclusive) {
        return minInclusive;
    }
    return nextInt(rnd, maxInclusive - minInclusive + 1) + minInclusive;
}

static inline int providerBiasedToBottom(uint64_t* rnd, int minInclusive, int maxInclusive, int inner) {
    if (maxInclusive - minInclusive - inner + 1 <= 0) {
        return minInclusive;
    }
    int k = nextInt(rnd, maxInclusive - minInclusive - inner + 1);
    return nextInt(rnd, k + inner) + minInclusive;
}

static inline float providerConstantFloat(uint64_t* unused1_, float value, float unused2_) {
    (void)(unused1_);
    (void)(unused2_);
    return value;
}

static inline float providerUniformFloatBetween(uint64_t* rnd, float minInclusive, float maxExclusive) {
    return nextFloat(rnd) * (maxExclusive - minInclusive) + minInclusive;
}

static inline float providerTrapezoidFloatBetween(uint64_t* rnd, float min, float max, float plateau) {
    float f = max - min;
    float g = (f - plateau) / 2.0F;
    float h = f - g;
    float a = nextFloat(rnd);
    float b = nextFloat(rnd);
    return min + a * h + b * g;
}

/// Finds a suitable pseudo-random location in the specified area.
/// This function is used to determine the positions of spawn and strongholds.
/// Warning: accurate, but slow!
///
/// \param g generator for Overworld biomes
/// \param x,y,z origin for the search
/// \param radius square 'radius' of the search
/// \param validB valid biomes, as a bitset for biomes with 0 <= id < 64
/// \param validM valid biomes, as a bitset for biomes with 192 <= id < 256
/// \param rng random obj, initialise using setSeed(rnd, world_seed)
/// \param passes (output) number of valid biomes passed, NULL to ignore
Pos locateBiome(
        const Generator *g, int x, int y, int z, int radius,
        uint64_t validB, uint64_t validM, uint64_t *rng, int *passes);

/// Get the shadow seed.
static inline uint64_t getShadow(uint64_t seed)
{
    return -7379792620528906219LL - seed;
}



//==============================================================================
// Validating Structure Positions
//==============================================================================

/// Performs a biome check near the specified block coordinates to determine
/// whether a structure of the given type could spawn there. You can get the
/// block positions using getStructurePos().
/// The generator, 'g', should be initialized for the correct MC version,
/// dimension and seed. The generator may be temporarily modified during the
/// function call, but will be restored upon return.
/// The 'flags' argument is optional structure specific information, such as the
/// biome variant for villages.
int isViableStructurePos(int structType, Generator *g, int blockX, int blockZ, uint32_t flags);

/// Checks if the specified structure type could generate in the given biome.
int isViableFeatureBiome(int mc, int structureType, int biomeID);

/// Some structures in 1.18 now only spawn if the surface is sufficiently high
/// at all four bounding box corners. This affects primarily Desert_Pyramids,
/// Jungle_Temples and Mansions.
/// Currently cubiomes does not provide overworld surface height and cannot
/// check it, but we can rule out some unlikely positions based biomes.
///
/// This function is meant only for the 1.18 Overworld and is subject to change.
int isViableStructureTerrain(int structType, Generator *g, int blockX, int blockZ);

/// End Cities require a sufficiently high surface in addition to a biome check.
/// The world seed should be applied to the EndNoise and SurfaceNoise before
/// calling this function. (Use `initSurfaceNoise` for initialization.)
int isViableEndCityTerrain(const Generator *g, const SurfaceNoise *sn,
        int blockX, int blockZ);

/// Verifies whether the terrain is viable for the nether fossil to generate.
///
/// Populates sv.y with the accurate y coordinate.
///
/// \param cx the chunk X coordinate
/// \param cz the chunk Z coordinate
/// \param sv the structure variant info
/// \param base3dNoise the nether terrain noise
/// \param mc
/// \return 1 if viable
int isViableNetherFossilTerrain(int cx, int cz, StructureVariant *sv, BlendedNoise *base3dNoise, int mc);

/// Checks whether the nether fossil has a dried ghast. Before calling this function,
/// call isViableNetherFossilTerrain first.
///
/// \param cx the chunk X coordinate
/// \param cz the chunk Z coordinate
/// \param seed the world seed
/// \param sv the structure variant info
/// \return 1 if the nether fossil has a dried ghast
int netherFossilHasGhast(int cx, int cz, uint64_t seed, StructureVariant* sv);


//==============================================================================
// Finding Properties of Structures
//==============================================================================

/// Initialises and returns a random seed used in the (16x16) chunk generation.
/// This random object is used for recursiveGenerate() which is responsible for
/// generating caves, ravines, mineshafts, and virtually all other structures.
inline static
uint64_t chunkGenerateRnd(uint64_t worldSeed, int chunkX, int chunkZ)
{
    uint64_t rnd;
    setSeed(&rnd, worldSeed);
    uint64_t x = nextLong(&rnd);
    uint64_t z = nextLong(&rnd);
    rnd = (x * chunkX) ^ (z * chunkZ) ^ worldSeed;
    setSeed(&rnd, rnd);
    return rnd;
}

/// Get data, such as rotation and bounding box of a structure instance.
/// (Supports only some structure types.)
///
/// \param[out] sv structure variant
/// \param structType structure type
/// \param mc Minecraft version
/// \param seed world seed
/// \param blockX,blockZ structure origin
/// \param biomeID biome at the structure, used by biome-dependent variants
/// such as villages and abandoned camps, otherwise may be -1
/// \return zero on failure
int getVariant(StructureVariant *sv, int structType, int mc, uint64_t seed,
        int blockX, int blockZ, int biomeID);

/// Get the distinct loot table count for chests in the structure.
///
/// \param structure the structure type
/// \param mc the Minecraft version
/// \return the distinct count
int getLootTableCountForStructure(int structure, int mc);

/// Get a list of structure pieces for the given structure. Not all structures are supported.
/// For the supported structures, each structure piece has information about the name, (basic)
/// position, chest count, and loot table and seeds for each chest. The number of pieces is
/// returned.
///
/// The buffer must hold at least `n` pieces for Fortress, Stronghold and Mineshaft, where
/// `n` limits generation and may stop it early. End_City requires at least END_CITY_PIECES_MAX
/// slots. Igloo requires sv->size+2 slots when it has a basement, otherwise one;
/// Abandoned_Camp requires two; other supported types require one. For these fixed-size cases
/// `n` is not checked against the buffer.
///
/// Read chest arrays only up to each piece's `chestCount`. Only fields provided by the
/// particular structure are meaningful; not every type fills bounding boxes or accurate Y
/// coordinates.
///
/// \param[out] list output buffer
/// \param n generation limit for Fortress, Stronghold and Mineshaft (see above)
/// \param stype the structure type
/// \param ssconf the structure salt config
/// \param[in] sv structure variant, may not be required, see the implementation
/// \param mc the Minecraft version
/// \param seed the world seed
/// \param posX the block X-coordinate as yielded by getStructurePos
/// \param posZ the block Z-coordinate as yielded by getStructurePos
/// \return the number of pieces written, or -1 for an unsupported structure type
int getStructurePieces(Piece *list, int n, int stype, StructureSaltConfig ssconf, StructureVariant *sv, int mc, uint64_t seed, int posX, int posZ);

/// Find the 20 fixed inner positions where End Gateways generate upon defeating
/// the Dragon. The positions are written to 'src' in generation order.
void getFixedEndGateways(int mc, uint64_t seed, Pos src[20]);

/// Get initial destination of the outer linked Gateway for an inner source Gateway.
/// (mc > MC_1_12)
///
/// \param src inner Gateway position in block coordinates
/// \param[out] dst optional search position in block coordinates before the
/// final surface search
/// \return the selected chunk coordinates
Pos getLinkedGatewayChunk(const EndNoise *en, const SurfaceNoise *sn,
    uint64_t seed, Pos src, Pos *dst);
/// Completes the outer Gateway destination search, accounting for terrain.
///
/// \param src inner Gateway position in block coordinates
/// \return the final outer Gateway in block coordinates
Pos getLinkedGatewayPos(const EndNoise *en, const SurfaceNoise *sn,
    uint64_t seed, Pos src);


enum
{
    HouseSmall, Church, Library, WoodHut, Butcher, FarmLarge, FarmSmall,
    Blacksmith, HouseLarge, HOUSE_NUM
};
/// Find the initial placement limits for each village house type. These are
/// upper bounds, not the number of houses actually placed. Valid for <1.14.
/// \param houses output number of houses for each entry in the house type
///               enum (i.e this should be an array of length HOUSE_NUM)
/// \param seed world seed
/// \param chunkX,chunkZ 16x16 chunk position of the village origin
///
/// \return the random object seed after finding these numbers.
uint64_t getHouseList(int *houses, int mc, uint64_t seed, int chunkX, int chunkZ);



//==============================================================================
// Seed Filters (generic)
//==============================================================================


/// Add the given biome 'id' to a biome set which is represented by the
/// bitfields mL and mM for ids 0-63 and 128-191, respectively.
static inline void idSetAdd(uint64_t *mL, uint64_t *mM, int id)
{
    switch (id & ~0x3f) {
    case 0:     *mL |= 1ULL << id;       break; // [0, 64)
    case 128:   *mM |= 1ULL << (id-128); break; // [128, 192)
    }
}

static inline int idSetTest(uint64_t mL, uint64_t mM, int id)
{
    switch (id & ~0x3f) {
    case 0:     return !!(mL & (1ULL << id));       // [0, 64)
    case 128:   return !!(mM & (1ULL << (id-128))); // [128, 192)
    }
    return 0;
}

/// Samples biomes within the specified range and checks that at least a given
/// proportion of the biomes in that area evaluate as successes.
///
/// \param g biome generator
/// \param r range to be checked
/// \param rng random number seed for the sampling positions
/// \param coverage minimum coverage of successful evaluations, [0,1]
/// \param confidence confidence level, (0,1), e.g. 0.95 for a 95% confidence
/// \param eval evaluation function - 0:fail, 1:success, -1:skip, else:abort
/// \param data data argument for eval()
///
/// \return non-zero if a sufficient proportion of the sampled positions
/// evaluated as successes. Returns zero if all samples were skipped.
int monteCarloBiomes(
        Generator         * g,
        Range               r,
        uint64_t          * rng,
        double              coverage,
        double              confidence,
        int (*eval)(Generator *g, int scale, int x, int y, int z, void *data),
        void              * data
        );


//==============================================================================
// Seed Filters (for versions up to 1.17)
//==============================================================================


/// Creates a biome filter configuration from a given list of required and
/// excluded biomes. Biomes should not appear in both lists. Lists of length
/// zero may be passed as null.
void setupBiomeFilter(
    BiomeFilter *bf,
    int mc, uint32_t flags,
    const int *required, int requiredLen,
    const int *excluded, int excludedLen,
    const int *matchany, int matchanyLen);

/// Starts to generate the specified range and checks if the biomes meet the
/// requirements of the biome filter, returning either:
/// 0 (failed),
/// 1 (okay, area is fully generated), or
/// 2 (okay, incomplete generation).
///
/// The area will be generated inside the cache (if != NULL) but is only
/// defined if the generation was fully completed (check return value).
/// More aggressive filtering can be enabled with the flags which may yield
/// some false negatives in exchange for speed.
///
/// The generator should be set up for the correct version, however the
/// dimension and seed will be applied internally. This will modify the
/// generator into a partially initialized state that is not valid to use
/// outside this function without re-applying a seed.
///
/// \param g biome generator
/// \param cache working buffer and output (nullable)
/// \param r range to be checked
/// \param dim dimension (0:Overworld, -1:Nether, +1:End)
/// \param seed world seed
/// \param filter biome requirements to be met
/// \param stop occasional check for abort (nullable)
int checkForBiomes(
        Generator         * g,
        int               * cache,
        Range               r,
        int                 dim,
        uint64_t            seed,
        const BiomeFilter * filter,
        volatile char     * stop // should be atomic, but is fine as stop flag
        );

/// Specialization of checkForBiomes() for a LayerStack, i.e. the Overworld up
/// to 1.17.
///
/// \param ls layered generator (will be modified!)
/// \param entry generation entry point (setLayerSeed() may be applied here)
/// \param cache working buffer, and output (if != NULL)
/// \param seed world seed
/// \param x,z,w,h requested area
/// \param filter biomes to be checked for
int checkForBiomesAtLayer(
        LayerStack        * ls,
        Layer             * entry,
        int               * cache,
        uint64_t            seed,
        int                 x,
        int                 z,
        unsigned int        w,
        unsigned int        h,
        const BiomeFilter * filter
        );

/// Checks that the area (x,z,w,h) at layer Special, scale 1:1024 contains the
/// temperature category requirements defined by 'tc' as:
/// if (tc[TEMP_CAT] >= 0) require at least this many entries of this category
/// if (tc[TEMP_CAT] <  0) avoid, there shall be no entries of this category
/// TEMP_CAT is any of:
/// Oceanic, Warm, Lush, Cold, Freeing, Special+Warm, Special+Lush, Special+Cold
/// For 1.7-1.17 only.
int checkForTemps(LayerStack *g, uint64_t seed, int x, int z, int w, int h, const int tc[9]);

/// Find the center positions for a given biome id.
/// \param pos output biome center positions
/// \param siz output size of biomes (nullable)
/// \param nmax maximum number of output entries
/// \param g generator, should be initialized for overworld generation
/// \param r area to examine, requires: scale = 4, sy = 1
/// \param match biome id to find
/// \param minsiz minimum size of output biomes
/// \param tol border tolerance
/// \param stop stopping flag (nullable)
/// \return the number of entries written to pos and siz.
int getBiomeCenters(
        Pos           * pos,
        int           * siz,
        int             nmax,
        Generator     * g,
        Range           r,
        int             match,
        int             minsiz,
        int             tol,
        volatile char * stop
        );

/// Checks if a biome may generate given a version and layer ID as entry point.
/// The supported layers are:
/// L_BIOME_256, L_BAMBOO_256, L_BIOME_EDGE_64, L_HILLS_64, L_SUNFLOWER_64,
/// L_SHORE_16, L_RIVER_MIX_4, L_OCEAN_MIX_4, L_VORONOI_1
/// (provided the version matches)
int canBiomeGenerate(int layerId, int mc, uint32_t flags, int biomeID);

/// Given a 'biomeID' at a generation 'layerId', this functions finds which
/// biomes may generate from it. The result is stored in the bitfields:
/// \param mL for ids 0-63
/// \param mM for ids 128-191
void genPotential(uint64_t *mL, uint64_t *mM, int layerId, int mc, uint32_t flags, int biomeID);

/// Gets the biomes that can generate in the given version and layer ID.
/// In contrast to canBiomeGenerate() and genPotential() it also supports
/// L_OCEAN_TEMP_256 and 1.18+, where the layerId is ignored.
/// \param mL for ids 0-63
/// \param mM for ids 128-191
void getAvailableBiomes(uint64_t *mL, uint64_t *mM, int layerId, int mc, uint32_t flags);

//==============================================================================
// Biome Noise Finders (for 1.18+)
//==============================================================================

/// Runs a gradient descent towards the minimum of the noise parameter times a
/// given factor. The algorithm is restricted to the area (x,z,w,h) and starts
/// at (i0,j0) relative to (x,z). The iteration is terminated when either
/// 1) a fix point has been reached,
/// 2) maxiter iterations have been completed,
/// 3) or the sampling position has moved more than maxrad away from (i0,j0).
///
/// Alpha is an optimization argument that is used to determine the length of
/// large steps based on the current gradient.
///
/// Optionally, the iteration can also call the custom function:
///  func(data, x, z, factor*para_noise(x,z));
///
/// The return value is the minimum value reached.
double getParaDescent(const DoublePerlinNoise *para, double factor,
    int x, int z, int w, int h, int i0, int j0, int maxrad,
    int maxiter, double alpha, void *data, int (*func)(void*,int,int,double));

/// Determines the value range of a climate noise parameter over the given area.
/// The sampling has scale 1:4 and sampling shift is not considered, so biomes
/// could potentially *leak* in at the boarders.
/// An optional function:
///  func(data, x, z, climate_noise(x,z))
/// is called in each gradient descent iteration. If this function returns
/// non-zero the search is aborted, the results are undefined and a non-zero
/// error is returned.
///
/// The results are written to pmin and pmax (which would be cast to an integer
/// during boime mapping). Nullable, to look for minima and maxima separately.
int getParaRange(const DoublePerlinNoise *para, double *pmin, double *pmax,
    int x, int z, int w, int h, void *data, int (*func)(void*,int,int,double));

/// Gets the min/max parameter values within which a biome change can occur.
const int *getBiomeParaExtremes(int mc);

/// Gets the min/max possible noise parameter values at which the given biome
/// can generate. The values are in min/max pairs in order of:
/// temperature, humidity, continentalness, erosion, depth, weirdness.
const int *getBiomeParaLimits(int mc, int id);

/// Determines which biomes are able to generate given a set of climate
/// parameter limits. Possible biomes are marked non-zero in the 'ids'.
void getPossibleBiomesForLimits(char ids[256], int mc, int limits[6][2]);

/// Find the largest rectangle in ids[sz][sx] which consists only of 'match'.
/// The limit corners are written to p0 and p1. Returned is the rectangle's area.
int getLargestRec(int match, const int *ids, int sx, int sz, Pos *p0, Pos *p1);

//==============================================================================
// Implementaions for Functions that Ideally Should be Inlined
//==============================================================================


static inline ATTR(const)
Pos getFeatureChunkInRegion(StructureConfig config, uint64_t seed, int regX, int regZ)
{
    /*
    // Vanilla like implementation.
    setSeed(&seed, regX*341873128712 + regZ*132897987541 + seed + config.salt);

    Pos pos;
    pos.x = nextInt(&seed, 24);
    pos.z = nextInt(&seed, 24);
    */
    Pos pos;
    const uint64_t K = 0x5deece66dULL;
    const uint64_t M = (1ULL << 48) - 1;
    const uint64_t b = 0xb;

    // set seed
    seed = seed + regX*341873128712ULL + regZ*132897987541ULL + config.salt;
    seed = (seed ^ K);
    seed = (seed * K + b) & M;

    uint64_t r = config.chunkRange;
    if (r & (r-1))
    {
        pos.x = (int)(seed >> 17) % r;
        seed = (seed * K + b) & M;
        pos.z = (int)(seed >> 17) % r;
    }
    else
    {
        // Java RNG treats powers of 2 as a special case.
        pos.x = (int)((r * (seed >> 17)) >> 31);
        seed = (seed * K + b) & M;
        pos.z = (int)((r * (seed >> 17)) >> 31);
    }

    return pos;
}

static inline ATTR(const)
Pos getFeaturePos(StructureConfig config, uint64_t seed, int regX, int regZ)
{
    Pos pos = getFeatureChunkInRegion(config, seed, regX, regZ);

    pos.x = (int)(((uint64_t)regX*config.regionSize + pos.x) << 4);
    pos.z = (int)(((uint64_t)regZ*config.regionSize + pos.z) << 4);
    return pos;
}

static inline ATTR(const)
Pos getLargeStructureChunkInRegion(StructureConfig config, uint64_t seed, int regX, int regZ)
{
    Pos pos;
    const uint64_t K = 0x5deece66dULL;
    const uint64_t M = (1ULL << 48) - 1;
    const uint64_t b = 0xb;

    //TODO: power of two chunk ranges...

    // set seed
    seed = seed + regX*341873128712ULL + regZ*132897987541ULL + config.salt;
    seed = (seed ^ K);

    seed = (seed * K + b) & M;
    pos.x = (int)(seed >> 17) % config.chunkRange;
    seed = (seed * K + b) & M;
    pos.x += (int)(seed >> 17) % config.chunkRange;

    seed = (seed * K + b) & M;
    pos.z = (int)(seed >> 17) % config.chunkRange;
    seed = (seed * K + b) & M;
    pos.z += (int)(seed >> 17) % config.chunkRange;

    pos.x >>= 1;
    pos.z >>= 1;

    return pos;
}

static inline ATTR(const)
Pos getLargeStructurePos(StructureConfig config, uint64_t seed, int regX, int regZ)
{
    Pos pos = getLargeStructureChunkInRegion(config, seed, regX, regZ);

    pos.x = (int)(((uint64_t)regX*config.regionSize + pos.x) << 4);
    pos.z = (int)(((uint64_t)regZ*config.regionSize + pos.z) << 4);
    return pos;
}



#ifdef __cplusplus
}
#endif

#endif // FINDERS_H_
