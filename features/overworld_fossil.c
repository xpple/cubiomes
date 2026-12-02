#include "overworld_fossil.h"

ATTR(always_inline)
static inline int imax(int a, int b) {
    return a > b ? a : b;
}

// largest template is 13 blocks wide, so at most 5 noise columns per axis
typedef struct {
    const TerrainNoise *tn;
    int cellX, cellZ, minY;
    uint64_t sampled[5][5];
    double noise[5][5][49];
} FossilTerrain;

static const double* fossilNoiseColumn(FossilTerrain *t, int x, int z, int y0, int y1) {
    uint64_t mask = ((1ULL << (y1 - y0 + 1)) - 1) << y0;
    uint64_t *sampled = &t->sampled[x][z];
    double *noise = t->noise[x][z];
    uint64_t missing = mask & ~*sampled;
    if (missing) {
        int lo = __builtin_ctzll(missing);
        int hi = 63 - __builtin_clzll(missing);
        sampleNoiseColumn(t->tn, t->cellX + x, t->cellZ + z, lo, hi, noise + lo);
        *sampled |= mask;
    }
    return noise + y0;
}

static inline int fossilSolid(FossilTerrain *t, int x, int y, int z) {
    int cx = (x >> 2) - t->cellX, cz = (z >> 2) - t->cellZ;
    int cy = (y - t->minY) >> 3;
    double px = (x & 3) / 4.0, py = (y & 7) / 8.0, pz = (z & 3) / 4.0;
    int dy = py != 0;
    const double *a = fossilNoiseColumn(t, cx, cz, cy, cy + dy);
    const double *b = pz ? fossilNoiseColumn(t, cx, cz + 1, cy, cy + dy) : a;
    const double *c = px ? fossilNoiseColumn(t, cx + 1, cz, cy, cy + dy) : a;
    const double *d = px ? (pz ? fossilNoiseColumn(t, cx + 1, cz + 1, cy, cy + dy) : c) : b;
    double noise = t->tn->g.mc < MC_1_18
        ? lerp3(py, px, pz, a[0], a[dy], c[0], c[dy], b[0], b[dy], d[0], d[dy])
        : lerp3(px, py, pz, a[0], c[0], a[dy], c[dy], b[0], d[0], b[dy], d[dy]);
    return noise > 0;
}

// return the height clamped to [floor, cap]
static inline int fossilHeight(FossilTerrain *t, int x, int z, int floor, int cap) {
    int y = cap - 1;
    if (fossilSolid(t, x, y, z)) {
        return cap;
    }
    int maxY = t->tn->g.mc < MC_1_18 ? 256 : 320;
    for (int above = cap; above < maxY; ++above) {
        if (fossilSolid(t, x, above, z)) {
            return cap;
        }
    }
    while (--y >= floor) {
        if (fossilSolid(t, x, y, z)) {
            return y + 1;
        }
    }
    return floor;
}

int getOverworldFossilSalt(int type, int mc, int biome, StructureSaltConfig *ssconf) {
    static const StructureSaltConfig
    ss_coal_fossil_113 =                            {5, 0},
    ss_coal_fossil_116_desert =                     {3, 2},
    ss_coal_fossil_116_swamp =                      {3, 2},
    ss_coal_fossil_116_swamp_hills =                {3, 3},
    ss_coal_fossil_118 =                            {3, 0},

    ss_diamond_fossil_118 =                         {3, 1};

    switch (type) {
    case Coal_Fossil:
        if (mc < MC_1_16_1) *ssconf = ss_coal_fossil_113;
        else if (mc < MC_1_18) {
            if (biome == desert) *ssconf = ss_coal_fossil_116_desert;
            else if (biome == swamp) *ssconf = ss_coal_fossil_116_swamp;
            else if (biome == swamp_hills) *ssconf = ss_coal_fossil_116_swamp_hills;
            else return 0;
        }
        else *ssconf = ss_coal_fossil_118;
        return mc >= MC_1_13;
    case Diamond_Fossil:
        *ssconf = ss_diamond_fossil_118;
        return mc >= MC_1_18;
    default: return 0;
    }
}

int isViableOverworldFossil(int cx, int cz, int type, const TerrainNoise *tn, StructureSaltConfig ssconf, FossilVariant *variant) {
    int mc = tn->g.mc;
    if (tn->g.dim != DIM_OVERWORLD) {
        return 0;
    }
    variant->type = type;
    variant->numOreBlocks = -1;
    Pos3 *pos = &variant->pos;
    *pos = (Pos3) {cx << 4, 0, cz << 4};
    uint64_t populationSeed = getPopulationSeed(tn->g.mc, tn->g.seed, pos->x, pos->z);
    const int legacy = tn->g.mc <= MC_1_17;
    RandomSource rnd = {.type = legacy ? JAVA_RANDOM : XOROSHIRO_J};
    absSetSeed(&rnd, populationSeed + ssconf.generationStep * 10000 + ssconf.decoratorIndex);
    if (absNextFloat(&rnd) >= 1.0F / 64) {
        return 0;
    }

    int biome;
    if (mc <= MC_1_13) {
        biome = getBiomeAt(&tn->g, 1, pos->x + 16, 0, pos->z + 16);
    } else if (mc < MC_1_16_1) {
        biome = getBiomeAt(&tn->g, 1, pos->x + 8, 8, pos->z + 8);
    } else if (legacy) {
        biome = getBiomeAt(&tn->g, 4, (pos->x + 8) >> 2, 8 >> 2, (pos->z + 8) >> 2);
    } else {
        pos->x += absNextInt(&rnd, 16);
        pos->z += absNextInt(&rnd, 16);
        pos->y = type == Coal_Fossil ? absNextInt(&rnd, 320) : absNextIntBetween(&rnd, -64, -8);
        biome = getBiomeAt(&tn->g, 1, pos->x, pos->y, pos->z);
    }
    switch (biome) {
    case desert:
    case swamp:
        break;
    case desert_hills:
    case desert_lakes:
        if (mc >= MC_1_16_1) return 0;
        break;
    case swamp_hills:
        if (!legacy) return 0;
        break;
    case mangrove_swamp:
        if (mc < MC_1_19_2) return 0;
        break;
    default:
        return 0;
    }

    // before 1.16, the template and offsets use the shared world RNG
    // the fossil always generates, though
    if (mc < MC_1_16_1) {
        return 1;
    }

    int rot = absNextInt(&rnd, 4);
    variant->rot = rot;
    int fossilIndex = absNextInt(&rnd, 8);
    variant->fossilIndex = fossilIndex;
    static const Pos3 sizes[8] = {
        {3, 3, 13}, {5, 4, 13}, {7, 4, 13}, {9, 5, 13},
        {6, 5, 7}, {7, 5, 5}, {5, 4, 5}, {4, 4, 4},
    };
    int sx, sy, sz;
    variant->sx = sx = ((rot & 1) ? sizes[fossilIndex].z : sizes[fossilIndex].x);
    variant->sz = sz = ((rot & 1) ? sizes[fossilIndex].x : sizes[fossilIndex].z);
    variant->sy = sy = sizes[fossilIndex].y;
    int lowestSurfaceY = legacy ? 256 : pos->y;
    pos->x += legacy ? absNextInt(&rnd, 16 - sx) : -sx / 2;
    pos->z += legacy ? absNextInt(&rnd, 16 - sz) : -sz / 2;
    int levelMinY = legacy ? 0 : -64;
    int depth = 15 + absNextInt(&rnd, 10);
    int floor = levelMinY + 10 + depth;
    FossilTerrain terrain = {.tn = tn, .cellX = pos->x >> 2, .cellZ = pos->z >> 2, .minY = levelMinY};

    if (legacy) {
        // legacy heights start at the world top
        int nx = ((pos->x + sx + 2) >> 2) - terrain.cellX;
        int nz = ((pos->z + sz + 2) >> 2) - terrain.cellZ;
        for (int x = 0; x <= nx; ++x) {
            for (int z = 0; z <= nz; ++z) {
                fossilNoiseColumn(&terrain, x, z, floor >> 3, 32);
            }
        }
    }

    for (int x = 0; x < sx && lowestSurfaceY > floor; ++x) {
        for (int z = 0; z < sz && lowestSurfaceY > floor; ++z) {
            lowestSurfaceY = fossilHeight(&terrain, pos->x + x, pos->z + z, floor, lowestSurfaceY);
        }
    }
    pos->y = imax(lowestSurfaceY - depth, levelMinY + 10);

    if (mc >= MC_1_17) {
        int empty = 0;
        for (int i = 0; i < 8; ++i) {
            int x = pos->x + ((i & 1) ? sx - 1 : 0);
            int y = pos->y + ((i & 2) ? sy - 1 : 0);
            int z = pos->z + ((i & 4) ? sz - 1 : 0);
            if (!fossilSolid(&terrain, x, y, z) && ++empty > 4) {
                return 0;
            }
        }
    }
    // StructureTemplate.getZeroPositionWithTransform
    if (rot == 1 || rot == 2) pos->x += sx - 1;
    if (rot == 2 || rot == 3) pos->z += sz - 1;

    static const uint8_t boneCounts[8] = {37, 61, 97, 121, 86, 75, 58, 32};
    // skip bone decay and the two palette selections
    absSkipN(&rnd, boneCounts[fossilIndex] + 2);
    // spine_3's ore overlay contains seven more blocks than its bone template
    int overlayCount = boneCounts[fossilIndex] + (fossilIndex == 2 ? 7 : 0);
    variant->numOreBlocks = 0;
    for (int i = 0; i < overlayCount; ++i) {
        variant->numOreBlocks += absNextFloat(&rnd) <= 0.1F;
    }
    return 1;
}
