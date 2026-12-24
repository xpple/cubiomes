#include "ocean_ruin.h"

#include <string.h>

STRUCT(OceanRuinTemplateInfo) {
    const Pos chest;
    const int hasChest;
    const int type;
    const char *name;
};

static const OceanRuinTemplateInfo warmSmall[8] = {
    {{3, 1}, 1, OR_WARM_1, "underwater_ruin/warm_1"},
    {{3, 4}, 1, OR_WARM_2, "underwater_ruin/warm_2"},
    {{3, 4}, 1, OR_WARM_3, "underwater_ruin/warm_3"},
    {{1, 2}, 1, OR_WARM_4, "underwater_ruin/warm_4"},
    {{3, 4}, 1, OR_WARM_5, "underwater_ruin/warm_5"},
    {{4, 4}, 1, OR_WARM_6, "underwater_ruin/warm_6"},
    {{3, 3}, 1, OR_WARM_7, "underwater_ruin/warm_7"},
    {{3, 3}, 1, OR_WARM_8, "underwater_ruin/warm_8"},
};

static const OceanRuinTemplateInfo warmBig[4] = {
    {{11, 8}, 1, OR_BIG_WARM_4, "underwater_ruin/big_warm_4"},
    {{7, 7}, 1, OR_BIG_WARM_5, "underwater_ruin/big_warm_5"},
    {{10, 9}, 1, OR_BIG_WARM_6, "underwater_ruin/big_warm_6"},
    {{11, 7}, 1, OR_BIG_WARM_7, "underwater_ruin/big_warm_7"},
};

static const OceanRuinTemplateInfo coldSmall[8][3] = {
    {{{3, 5}, 1, OR_BRICK_1, "underwater_ruin/brick_1"}, {{3, 5}, 1, OR_CRACKED_1, "underwater_ruin/cracked_1"}, {{0, 0}, 0, OR_MOSSY_1, "underwater_ruin/mossy_1"}},
    {{{2, 1}, 1, OR_BRICK_2, "underwater_ruin/brick_2"}, {{2, 1}, 1, OR_CRACKED_2, "underwater_ruin/cracked_2"}, {{2, 1}, 1, OR_MOSSY_2, "underwater_ruin/mossy_2"}},
    {{{1, 5}, 1, OR_BRICK_3, "underwater_ruin/brick_3"}, {{1, 5}, 1, OR_CRACKED_3, "underwater_ruin/cracked_3"}, {{1, 5}, 1, OR_MOSSY_3, "underwater_ruin/mossy_3"}},
    {{{1, 4}, 1, OR_BRICK_4, "underwater_ruin/brick_4"}, {{1, 4}, 1, OR_CRACKED_4, "underwater_ruin/cracked_4"}, {{1, 4}, 1, OR_MOSSY_4, "underwater_ruin/mossy_4"}},
    {{{4, 4}, 1, OR_BRICK_5, "underwater_ruin/brick_5"}, {{4, 4}, 1, OR_CRACKED_5, "underwater_ruin/cracked_5"}, {{4, 4}, 1, OR_MOSSY_5, "underwater_ruin/mossy_5"}},
    {{{2, 2}, 1, OR_BRICK_6, "underwater_ruin/brick_6"}, {{2, 2}, 1, OR_CRACKED_6, "underwater_ruin/cracked_6"}, {{2, 2}, 1, OR_MOSSY_6, "underwater_ruin/mossy_6"}},
    {{{1, 3}, 1, OR_BRICK_7, "underwater_ruin/brick_7"}, {{1, 3}, 1, OR_CRACKED_7, "underwater_ruin/cracked_7"}, {{1, 3}, 1, OR_MOSSY_7, "underwater_ruin/mossy_7"}},
    {{{3, 4}, 1, OR_BRICK_8, "underwater_ruin/brick_8"}, {{3, 4}, 1, OR_CRACKED_8, "underwater_ruin/cracked_8"}, {{3, 4}, 1, OR_MOSSY_8, "underwater_ruin/mossy_8"}},
};

static const OceanRuinTemplateInfo coldBig[4][3] = {
    {{{5, 4}, 1, OR_BIG_BRICK_1, "underwater_ruin/big_brick_1"}, {{5, 4}, 1, OR_BIG_CRACKED_1, "underwater_ruin/big_cracked_1"}, {{5, 4}, 1, OR_BIG_MOSSY_1, "underwater_ruin/big_mossy_1"}},
    {{{9, 10}, 1, OR_BIG_BRICK_2, "underwater_ruin/big_brick_2"}, {{9, 10}, 1, OR_BIG_CRACKED_2, "underwater_ruin/big_cracked_2"}, {{9, 10}, 1, OR_BIG_MOSSY_2, "underwater_ruin/big_mossy_2"}},
    {{{12, 2}, 1, OR_BIG_BRICK_3, "underwater_ruin/big_brick_3"}, {{12, 2}, 1, OR_BIG_CRACKED_3, "underwater_ruin/big_cracked_3"}, {{12, 2}, 1, OR_BIG_MOSSY_3, "underwater_ruin/big_mossy_3"}},
    {{{5, 4}, 1, OR_BIG_BRICK_8, "underwater_ruin/big_brick_8"}, {{5, 4}, 1, OR_BIG_CRACKED_8, "underwater_ruin/big_cracked_8"}, {{5, 4}, 1, OR_BIG_MOSSY_8, "underwater_ruin/big_mossy_8"}},
};

static inline int isWarmOceanRuinBiome(int biome) {
    const uint64_t warm_bits = (1ULL << warm_ocean)
                             | (1ULL << lukewarm_ocean)
                             | (1ULL << deep_lukewarm_ocean)
                             | (1ULL << deep_warm_ocean);

    return (uint32_t) biome < 64 && ((1ULL << biome) & warm_bits);
}

static inline Pos rotateOceanRuinPos(Pos pos, int rotation) {
    switch (rotation)
    {
    case 0: return pos;
    case 1: return (Pos) {-pos.z, pos.x};
    case 2: return (Pos) {-pos.x, -pos.z};
    case 3: return (Pos) {pos.z, -pos.x};
    default: UNREACHABLE();
    }
}

static inline void initOceanRuinPiece(Piece *piece, const OceanRuinTemplateInfo *info, Pos origin, int rotation, int isLarge) {
    memset(piece, 0, sizeof(*piece));
    piece->name = info ? info->name : NULL;
    piece->pos = (Pos3) {origin.x, 0, origin.z};
    piece->rot = rotation;
    piece->type = info ? info->type : -1;

    Pos corner = rotateOceanRuinPos(isLarge ? (Pos) {15, 15} : (Pos) {5, 6}, rotation);
    piece->bb0 = (Pos3) {origin.x + (corner.x < 0 ? corner.x : 0), 0, origin.z + (corner.z < 0 ? corner.z : 0)};
    piece->bb1 = (Pos3) {origin.x + (corner.x > 0 ? corner.x : 0), isLarge ? 15 : 6, origin.z + (corner.z > 0 ? corner.z : 0)};
}

static inline int addTemplateAttempt(Piece *list, int n, int *count, Pos origin, int rotation, int isLarge, const OceanRuinTemplateInfo *info) {
    if (*count >= n) {
        return 0;
    }

    Piece piece;
    initOceanRuinPiece(&piece, info, origin, rotation, isLarge);
    if (info->hasChest) {
        Pos chest = rotateOceanRuinPos(info->chest, rotation);
        piece.chestCount = 1;
        piece.chestPoses[0] = (Pos) {origin.x + chest.x, origin.z + chest.z};
        piece.lootTables[0] = isLarge ? "chests/underwater_ruin_big" : "chests/underwater_ruin_small";
    }
    list[(*count)++] = piece;
    return 1;
}

static int addPieceAttempts(Piece *list, int n, int *count, uint64_t *pieceRng, Pos origin, int rotation, int isWarm, int isLarge) {
    if (isWarm) {
        int idx = nextInt(pieceRng, isLarge ? 4 : 8);
        return addTemplateAttempt(list, n, count, origin, rotation, isLarge, isLarge ? &warmBig[idx] : &warmSmall[idx]);
    }

    int idx = nextInt(pieceRng, isLarge ? 4 : 8);
    const OceanRuinTemplateInfo *templates = isLarge ? coldBig[idx] : coldSmall[idx];
    #pragma GCC unroll 3
    for (int i = 0; i < 3; i++) {
        if (!addTemplateAttempt(list, n, count, origin, rotation, isLarge, &templates[i])) {
            return 0;
        }
    }
    return 1;
}

static int addClusterRuinAttempts(Piece *list, int n, int *count, uint64_t *pieceRng, Pos origin, int mainRotation, int isWarm) {
    Piece mainPiece;
    initOceanRuinPiece(&mainPiece, NULL, origin, mainRotation, 1);

    Pos minCorner = {mainPiece.bb0.x, mainPiece.bb0.z};
    static const struct { int x, z, maxX, minZ, maxZ; } offsets[8] = {
        {-16,  16, 8, 1, 7},
        {-16,   0, 8, 1, 7},
        {-16, -16, 8, 4, 8},
        {  0,  16, 7, 1, 7},
        {  0, -16, 7, 4, 6},
        { 16,  16, 7, 3, 8},
        { 16,   0, 7, 1, 7},
        { 16, -16, 7, 4, 8},
    };
    Pos candidates[8];
    #pragma GCC unroll 8
    for (int i = 0; i < 8; i++) {
        candidates[i].x = minCorner.x + offsets[i].x + nextIntBetween(pieceRng, 1, offsets[i].maxX);
        candidates[i].z = minCorner.z + offsets[i].z + nextIntBetween(pieceRng, offsets[i].minZ, offsets[i].maxZ);
    }
    int candidateCount = 8;
    int clusterCount = nextIntBetween(pieceRng, 4, 8);

    for (int i = 0; i < clusterCount && candidateCount > 0; i++) {
        int candidateIdx = nextInt(pieceRng, candidateCount);
        Pos clusterOrigin = candidates[candidateIdx];
        candidateCount--;
        memmove(candidates + candidateIdx, candidates + candidateIdx + 1, (candidateCount - candidateIdx) * sizeof(*candidates));

        int clusterRotation = nextInt(pieceRng, 4);
        Piece clusterPiece;
        initOceanRuinPiece(&clusterPiece, NULL, clusterOrigin, clusterRotation, 0);
        if (hasIntersection(clusterPiece.bb0, clusterPiece.bb1, mainPiece.bb0, mainPiece.bb1)) {
            continue;
        }

        if (!addPieceAttempts(list, n, count, pieceRng, clusterOrigin, clusterRotation, isWarm, 0)) {
            return 0;
        }
    }
    return 1;
}

int getOceanRuinPieces(Piece *list, int n, const StructureVariant *sv, int mc, uint64_t seed, int posX, int posZ) {
    if (mc < MC_1_13 || n <= 0 || !list || !sv) {
        return -1;
    }

    uint64_t pieceRng = chunkGenerateRnd(seed, posX >> 4, posZ >> 4);
    int mainRotation = nextInt(&pieceRng, 4);
    int isLarge = nextFloat(&pieceRng) <= 0.3f;
    int isWarm = isWarmOceanRuinBiome(sv->biome);
    Pos origin = {posX & ~15, posZ & ~15};
    int count = 0;

    if (!addPieceAttempts(list, n, &count, &pieceRng, origin, mainRotation, isWarm, isLarge)) {
        return -1;
    }

    if (isLarge && nextFloat(&pieceRng) <= 0.9f) {
        if (!addClusterRuinAttempts(list, n, &count, &pieceRng, origin, mainRotation, isWarm)) {
            return -1;
        }
    }

    return count;
}

int getOceanRuinLoot(Piece *list, int n, StructureSaltConfig ssconf, const StructureVariant *sv, int mc, uint64_t seed, int posX, int posZ) {
    int count = getOceanRuinPieces(list, n, sv, mc, seed, posX, posZ);
    if (count < 0) {
        return -1;
    }

    struct {
        Pos chunk;
        RandomSource rnd;
    } states[OR_MAX_PIECES];
    int stateCount = 0;
    for (int i = 0; i < count; i++) {
        Piece *piece = &list[i];
        if (!piece->chestCount) {
            continue;
        }

        Pos chest = piece->chestPoses[0];
        Pos chunk = {chest.x & ~15, chest.z & ~15};
        int j = 0;
        while (j < stateCount && (states[j].chunk.x != chunk.x || states[j].chunk.z != chunk.z)) {
            j++;
        }
        RandomSource *rnd = &states[j].rnd;
        if (j == stateCount) {
            states[j].chunk = chunk;
            stateCount++;
            uint64_t populationSeed = getPopulationSeed(mc, seed, chunk.x, chunk.z);
            rnd->type = mc < MC_1_18 ? JAVA_RANDOM : XOROSHIRO_J;
            absSetSeed(rnd, populationSeed + ssconf.decoratorIndex + 10000 * ssconf.generationStep);
        }
        piece->lootSeeds[0] = absNextLong(rnd);

        // ocean ruin pieces can overwrite each other, keep old piece but remove the chest
        for (int k = 0; k < i; k++) {
            Piece *prev = &list[k];
            if (prev->chestCount > 0 && prev->chestPoses[0].x == chest.x && prev->chestPoses[0].z == chest.z) {
                prev->chestCount = 0;
                prev->chestPoses[0] = (Pos) {0, 0};
                prev->lootSeeds[0] = 0;
                prev->lootTables[0] = NULL;
            }
        }
    }
    return count;
}
