#ifndef RNG_H_
#define RNG_H_

#ifdef __STDC_FORMAT_MACROS
#undef __STDC_FORMAT_MACROS
#endif
#define __STDC_FORMAT_MACROS 1

#include <stdlib.h>
#include <stddef.h>
#include <inttypes.h>


///=============================================================================
///                      Compiler and Platform Features
///=============================================================================

typedef int8_t      i8;
typedef uint8_t     u8;
typedef int16_t     i16;
typedef uint16_t    u16;
typedef int32_t     i32;
typedef uint32_t    u32;
typedef int64_t     i64;
typedef uint64_t    u64;
typedef float       f32;
typedef double      f64;


#ifdef STRUCT
#undef STRUCT
#endif
#define STRUCT(S) typedef struct S S; struct S
#ifdef UNION
#undef UNION
#endif
#define UNION(S) typedef union S S; union S

#ifdef IABS
#undef IABS
#endif
#ifdef PREFETCH
#undef PREFETCH
#endif
#ifdef likely
#undef likely
#endif
#ifdef unlikely
#undef unlikely
#endif
#ifdef ATTR
#undef ATTR
#endif
#ifdef BSWAP32
#undef BSWAP32
#endif
#ifdef UNREACHABLE
#undef UNREACHABLE
#endif
#ifdef __GNUC__

#define IABS(X)                 __builtin_abs(X)
#define PREFETCH(PTR,RW,LOC)    __builtin_prefetch(PTR,RW,LOC)
#define likely(COND)            (__builtin_expect(!!(COND),1))
#define unlikely(COND)          (__builtin_expect((COND),0))
#define ATTR(...)               __attribute__((__VA_ARGS__))
#define BSWAP32(X)              __builtin_bswap32(X)
#define UNREACHABLE()           __builtin_unreachable()

#else

#define IABS(X)                 ((int)abs(X))
#define PREFETCH(PTR,RW,LOC)
#define likely(COND)            (COND)
#define unlikely(COND)          (COND)
#define ATTR(...)
static inline uint32_t BSWAP32(uint32_t x) {
    x = ((x & 0x000000ff) << 24) | ((x & 0x0000ff00) <<  8) |
        ((x & 0x00ff0000) >>  8) | ((x & 0xff000000) >> 24);
    return x;
}
#ifdef _MSC_VER
#define UNREACHABLE()           __assume(0)
#else
#define UNREACHABLE()           exit(1) // [[noreturn]]
#endif

#endif

/// imitate amd64/x64 rotate instructions

static inline ATTR(const, always_inline, artificial)
uint64_t rotl64(uint64_t x, uint8_t b)
{
    return (x << b) | (x >> (64-b));
}

static inline ATTR(const, always_inline, artificial)
uint32_t rotr32(uint32_t a, uint8_t b)
{
    return (a >> b) | (a << (32-b));
}

/// integer floor divide
static inline ATTR(const, always_inline)
int32_t floordiv(int32_t a, int32_t b)
{
    int32_t q = a / b;
    int32_t r = a % b;
    return q - ((a ^ b) < 0 && !!r);
}

/// integer floor modulo
static inline ATTR(const, always_inline)
int32_t floormod(int32_t a, int32_t b) {
    int32_t r = a % b;
    return r + ((a ^ b) < 0 && !!r) * b;
}

static inline uint64_t getSeedAt(int x, int y, int z) {
    int64_t l = (int64_t)(x * 3129871) ^ (int64_t)z * 116129781L ^ (int64_t)y;
    l = l * l * 42317861L + l * 11L;
    return (uint64_t) (l >> 16);
}

///=============================================================================
///                    C implementation of Java Random
///=============================================================================

static inline void setSeed(uint64_t *seed, uint64_t value)
{
    *seed = (value ^ 0x5deece66d) & ((1ULL << 48) - 1);
}

static inline int next(uint64_t *seed, const int bits)
{
    *seed = (*seed * 0x5deece66d + 0xb) & ((1ULL << 48) - 1);
    return (int) ((int64_t)*seed >> (48 - bits));
}

static inline int nextInt(uint64_t *seed, const int n)
{
    int bits, val;
    const int m = n - 1;

    if ((m & n) == 0) {
        uint64_t x = n * (uint64_t)next(seed, 31);
        return (int) ((int64_t) x >> 31);
    }

    do {
        bits = next(seed, 31);
        val = bits % n;
    }
    while ((int32_t)((uint32_t)bits - val + m) < 0);
    return val;
}

static inline int nextBoolean(uint64_t *seed)
{
    return next(seed, 1);
}

static inline uint64_t nextLong(uint64_t *seed)
{
    return ((uint64_t) next(seed, 32) << 32) + next(seed, 32);
}

static inline float nextFloat(uint64_t *seed)
{
    return next(seed, 24) / (float) (1 << 24);
}

static inline double nextDouble(uint64_t *seed)
{
    uint64_t x = (uint64_t)next(seed, 26);
    x <<= 27;
    x += next(seed, 27);
    return (int64_t) x / (double) (1ULL << 53);
}

#ifdef JAVA_NEXT_INT24
#undef JAVA_NEXT_INT24
#endif
/// A macro to generate the ideal assembly for X = nextInt(*S, 24)
/// This is a macro and not an inline function, as many compilers can make use
/// of the additional optimisation passes for the surrounding code.
#define JAVA_NEXT_INT24(S,X)                \
    do {                                    \
        uint64_t a = (1ULL << 48) - 1;      \
        uint64_t c = 0x5deece66dULL * (S);  \
        c += 11; a &= c;                    \
        (S) = a;                            \
        a = (uint64_t) ((int64_t)a >> 17);  \
        c = 0xaaaaaaab * a;                 \
        c = (uint64_t) ((int64_t)c >> 36);  \
        (X) = (int)a - (int)(c << 3) * 3;   \
    } while (0)


/// Jumps forwards in the random number sequence by simulating 'n' calls to next.
static inline void skipNextN(uint64_t *seed, uint64_t n)
{
    uint64_t m = 1;
    uint64_t a = 0;
    uint64_t im = 0x5deece66dULL;
    uint64_t ia = 0xb;
    uint64_t k;

    for (k = n; k; k >>= 1)
    {
        if (k & 1)
        {
            m *= im;
            a = im * a + ia;
        }
        ia = (im + 1) * ia;
        im *= im;
    }

    *seed = *seed * m + a;
    *seed &= 0xffffffffffffULL;
}

static inline int nextIntBetween(uint64_t *seed, const int min, const int max)
{
    return nextInt(seed, max - min + 1) + min;
}

static inline float nextFloatBetween(uint64_t *seed, const float minInclusive, const float maxExclusive) {
    return nextFloat(seed) * (maxExclusive - minInclusive) + minInclusive;
}

static inline uint64_t jAtPos(uint64_t seed, int x, int y, int z)
{
    uint64_t rnd = getSeedAt(x, y, z) ^ seed;
    setSeed(&rnd, rnd);
    return rnd;
}


///=============================================================================
///                               Xoroshiro 128
///=============================================================================

extern const uint64_t xrms[][128][2];

STRUCT(Xoroshiro)
{
    uint64_t lo, hi;
};

static inline void xSetSeed(Xoroshiro *xr, uint64_t value)
{
    const uint64_t XL = 0x9e3779b97f4a7c15ULL;
    const uint64_t XH = 0x6a09e667f3bcc909ULL;
    const uint64_t A = 0xbf58476d1ce4e5b9ULL;
    const uint64_t B = 0x94d049bb133111ebULL;
    uint64_t l = value ^ XH;
    uint64_t h = l + XL;
    l = (l ^ (l >> 30)) * A;
    h = (h ^ (h >> 30)) * A;
    l = (l ^ (l >> 27)) * B;
    h = (h ^ (h >> 27)) * B;
    l = l ^ (l >> 31);
    h = h ^ (h >> 31);
    xr->lo = l;
    xr->hi = h;
}

static inline uint64_t xNextLong(Xoroshiro *xr)
{
    uint64_t l = xr->lo;
    uint64_t h = xr->hi;
    uint64_t n = rotl64(l + h, 17) + l;
    h ^= l;
    xr->lo = rotl64(l, 49) ^ h ^ (h << 21);
    xr->hi = rotl64(h, 28);
    return n;
}

static inline int xNextInt(Xoroshiro *xr, uint32_t n)
{
    uint64_t r = (xNextLong(xr) & 0xFFFFFFFF) * n;
    if ((uint32_t)r < n)
    {
        while ((uint32_t)r < (~n + 1) % n)
        {
            r = (xNextLong(xr) & 0xFFFFFFFF) * n;
        }
    }
    return r >> 32;
}

static inline int xNextBoolean(Xoroshiro *xr)
{
    return xNextLong(xr) & 1ULL;
}

static inline double xNextDouble(Xoroshiro *xr)
{
    return (xNextLong(xr) >> (64-53)) * 1.1102230246251565E-16;
}

static inline float xNextFloat(Xoroshiro *xr)
{
    return (xNextLong(xr) >> (64-24)) * 5.9604645E-8F;
}

static inline void calcVecMul(const uint64_t m[128][2], Xoroshiro* xr) {
    // see xradv.c for details
    uint64_t hi = 0, lo = 0;

    #pragma GCC unroll 64
    for (int r = 0; r < 64; ++r) {
        const int bit = __builtin_popcountll((m[r][0] & xr->hi) ^ (m[r][1] & xr->lo)) & 1;
        if (bit) {
            hi |= 1ULL << (64 - r - 1);
        }
    }
    #pragma GCC unroll 64
    for (int r = 0; r < 64; ++r) {
        const int bit = __builtin_popcountll((m[r + 64][0] & xr->hi) ^ (m[r + 64][1] & xr->lo)) & 1;
        if (bit) {
            lo |= 1ULL << (64 - r - 1);
        }
    }

    xr->hi = hi;
    xr->lo = lo;
}

static inline void xSkipN(Xoroshiro *xr, uint64_t count)
{
    if (count < 100ULL * __builtin_popcountll(count)) {
        while (count-- > 0) {
            xNextLong(xr);
        }
        return;
    }
    int pow = 0;
    while (count > 0) {
        if (count & 1) {
            calcVecMul(xrms[pow], xr);
        }
        count >>= 1;
        ++pow;
    }
}

static inline int xNextIntBetween(Xoroshiro *xr, const int min, const int max)
{
    return xNextInt(xr, max - min + 1) + min;
}

static inline uint64_t xNextLongJ(Xoroshiro *xr)
{
    int32_t a = xNextLong(xr) >> 32;
    int32_t b = xNextLong(xr) >> 32;
    return ((uint64_t)a << 32) + b;
}

static inline int xNextIntJ(Xoroshiro *xr, uint32_t n)
{
    int bits, val;
    const int m = n - 1;

    if ((m & n) == 0) {
        uint64_t x = n * (xNextLong(xr) >> 33);
        return (int) ((int64_t) x >> 31);
    }

    do {
        bits = (xNextLong(xr) >> 33);
        val = bits % n;
    }
    while ((int32_t)((uint32_t)bits - val + m) < 0);
    return val;
}

static inline int xNextBooleanJ(Xoroshiro *xr) {
    return xNextLong(xr) >> (64-1);
}

static inline double xNextDoubleJ(Xoroshiro *xr)
{
    uint64_t a = xNextLong(xr);
    uint64_t b = xNextLong(xr);
    return ((a >> (64-26) << 27) + (b >> (64-27))) * 1.1102230246251565E-16;
}

static inline int xNextIntJBetween(Xoroshiro *xr, const int min, const int max)
{
    return xNextIntJ(xr, max - min + 1) + min;
}

static inline Xoroshiro xAtPos(Xoroshiro xr, int x, int y, int z)
{
    uint64_t l = getSeedAt(x, y, z);
    Xoroshiro xr2 = {l ^ xr.lo, xr.hi};
    return xr2;
}

enum {
    JAVA_RANDOM,
    XOROSHIRO,
    XOROSHIRO_J,
};

UNION(RandomState)
{
    uint64_t jr;
    Xoroshiro xr;
};

STRUCT(RandomSource)
{
    int type;
    union {
        uint64_t jr;
        Xoroshiro xr;
    };
};

static inline void absSetSeed(RandomSource *rnd, uint64_t seed) {
    switch (rnd->type) {
        case JAVA_RANDOM: setSeed(&rnd->jr, seed); return;
        case XOROSHIRO: xSetSeed(&rnd->xr, seed); return;
        case XOROSHIRO_J: xSetSeed(&rnd->xr, seed); return;
        default: UNREACHABLE();
    }
}

static inline void absSetSeedInternal(RandomSource *rnd, RandomState seed) {
    switch (rnd->type) {
    case JAVA_RANDOM: rnd->jr = seed.jr; return;
    case XOROSHIRO: rnd->xr = seed.xr; return;
    case XOROSHIRO_J: rnd->xr = seed.xr; return;
    default: UNREACHABLE();
    }
}

static inline uint64_t absNextLong(RandomSource *rnd) {
    switch (rnd->type) {
        case JAVA_RANDOM: return nextLong(&rnd->jr);
        case XOROSHIRO: return xNextLong(&rnd->xr);
        case XOROSHIRO_J: return xNextLongJ(&rnd->xr);
        default: UNREACHABLE();
    }
}

static inline int absNextInt(RandomSource *rnd, int n) {
    switch (rnd->type) {
        case JAVA_RANDOM: return nextInt(&rnd->jr, n);
        case XOROSHIRO: return xNextInt(&rnd->xr, n);
        case XOROSHIRO_J: return xNextIntJ(&rnd->xr, n);
        default: UNREACHABLE();
    }
}

static inline int absNextBoolean(RandomSource *rnd) {
    switch (rnd->type) {
    case JAVA_RANDOM: return nextBoolean(&rnd->jr);
    case XOROSHIRO: return xNextBoolean(&rnd->xr);
    case XOROSHIRO_J: return xNextBooleanJ(&rnd->xr);
    default: UNREACHABLE();
    }
}

static inline float absNextFloat(RandomSource *rnd) {
    switch (rnd->type) {
        case JAVA_RANDOM: return nextFloat(&rnd->jr);
        case XOROSHIRO: return xNextFloat(&rnd->xr);
        case XOROSHIRO_J: return xNextFloat(&rnd->xr);
        default: UNREACHABLE();
    }
}

static inline double absNextDouble(RandomSource *rnd) {
    switch (rnd->type) {
        case JAVA_RANDOM: return nextDouble(&rnd->jr);
        case XOROSHIRO: return xNextDouble(&rnd->xr);
        case XOROSHIRO_J: return xNextDoubleJ(&rnd->xr);
        default: UNREACHABLE();
    }
}

static inline int absNextIntBetween(RandomSource *rnd, int min, int max) {
    switch (rnd->type) {
        case JAVA_RANDOM: return nextIntBetween(&rnd->jr, min, max);
        case XOROSHIRO: return xNextIntBetween(&rnd->xr, min, max);
        case XOROSHIRO_J: return xNextIntJBetween(&rnd->xr, min, max);
        default: UNREACHABLE();
    }
}

static inline void absSkipN(RandomSource *rnd, uint64_t n) {
    switch (rnd->type) {
        case JAVA_RANDOM: skipNextN(&rnd->jr, n); return;
        case XOROSHIRO: xSkipN(&rnd->xr, n); return;
        case XOROSHIRO_J: xSkipN(&rnd->xr, n); return;
        default: UNREACHABLE();
    }
}

//==============================================================================
//                              MC Seed Helpers
//==============================================================================

/// The seed pipeline:
///
/// getLayerSalt(n)                -> layerSalt (ls)
/// layerSalt (ls), worldSeed (ws) -> startSalt (st), startSeed (ss)
/// startSeed (ss), coords (x,z)   -> chunkSeed (cs)
///
/// The chunkSeed alone is enough to generate the first PRNG integer with:
///   mcFirstInt(cs, mod)
/// subsequent PRNG integers are generated by stepping the chunkSeed forwards,
/// salted with startSalt:
///   cs_next = mcStepSeed(cs, st)

static inline uint64_t mcStepSeed(uint64_t s, uint64_t salt)
{
    return s * (s * 6364136223846793005ULL + 1442695040888963407ULL) + salt;
}

static inline int mcFirstInt(uint64_t s, int mod)
{
    int ret = (int)(((int64_t)s >> 24) % mod);
    if (ret < 0)
        ret += mod;
    return ret;
}

static inline int mcFirstIsZero(uint64_t s, int mod)
{
    return (int)(((int64_t)s >> 24) % mod) == 0;
}

static inline uint64_t getChunkSeed(uint64_t ss, int x, int z)
{
    uint64_t cs = ss + x;
    cs = mcStepSeed(cs, z);
    cs = mcStepSeed(cs, x);
    cs = mcStepSeed(cs, z);
    return cs;
}

static inline uint64_t getLayerSalt(uint64_t salt)
{
    uint64_t ls = mcStepSeed(salt, salt);
    ls = mcStepSeed(ls, salt);
    ls = mcStepSeed(ls, salt);
    return ls;
}

static inline uint64_t getStartSalt(uint64_t ws, uint64_t ls)
{
    uint64_t st = ws;
    st = mcStepSeed(st, ls);
    st = mcStepSeed(st, ls);
    st = mcStepSeed(st, ls);
    return st;
}

static inline uint64_t getStartSeed(uint64_t ws, uint64_t ls)
{
    uint64_t ss = ws;
    ss = getStartSalt(ss, ls);
    ss = mcStepSeed(ss, 0);
    return ss;
}


///============================================================================
///                               Arithmatic
///============================================================================


/* Linear interpolations
 */
static inline double lerp(double part, double from, double to)
{
    return from + part * (to - from);
}

static inline double lerp2(
        double dx, double dy, double v00, double v10, double v01, double v11)
{
    return lerp(dy, lerp(dx, v00, v10), lerp(dx, v01, v11));
}

static inline double lerp3(
        double dx, double dy, double dz,
        double v000, double v100, double v010, double v110,
        double v001, double v101, double v011, double v111)
{
    v000 = lerp2(dx, dy, v000, v100, v010, v110);
    v001 = lerp2(dx, dy, v001, v101, v011, v111);
    return lerp(dz, v000, v001);
}

static inline double clamp(double value, double min, double max)
{
    const double t = value < min ? min : value;
    return t > max ? max : t;
}

static inline double inverseLerp(double delta, double start, double end)
{
    return (delta - start) / (end - start);
}

static inline double map(double input, double inputMin, double inputMax, double outputMin, double outputMax) {
    return lerp(inverseLerp(input, inputMin, inputMax), outputMin, outputMax);
}

static inline double clampedLerp(double part, double from, double to)
{
    if (part <= 0) return from;
    if (part >= 1) return to;
    return lerp(part, from, to);
}

static inline double clampedMap(double input, double inputMin, double inputMax, double ouputMin, double outputMax) {
    return clampedLerp(inverseLerp(input, inputMin, inputMax), ouputMin, outputMax);
}

/// Find the modular inverse: (1/x) | mod m.
/// Assumes x and m are positive (less than 2^63), co-prime.
static inline ATTR(const)
uint64_t mulInv(uint64_t x, uint64_t m)
{
    uint64_t t, q, a, b, n;
    if ((int64_t)m <= 1)
        return 0; // no solution

    n = m;
    a = 0; b = 1;

    while ((int64_t)x > 1)
    {
        if (m == 0)
            return 0; // x and m are co-prime
        q = x / m;
        t = m; m = x % m;     x = t;
        t = a; a = b - q * a; b = t;
    }

    if ((int64_t)b < 0)
        b += n;
    return b;
}

extern const float MTH_SIN[65536];

static inline uint16_t mthSinIndex(double value) {
    // Java's double to long conversion followed by masking to 16 bits
    if (value < 0.0) return 0;
    if (value >= 0x1p63) return 65535;
    return (uint16_t)(int64_t)value;
}

static inline float mthSin(double angle) {
    return angle >= 0.0
        ? MTH_SIN[mthSinIndex(angle * 10430.378350470453 + 0.5)]
        : -MTH_SIN[mthSinIndex(-angle * 10430.378350470453 + 0.5)];
}

static inline float mthCos(double angle) {
    const double magnitude = angle >= 0.0 ? angle : -angle;
    return MTH_SIN[mthSinIndex(magnitude * 10430.378350470453 + 16384.0 + 0.5)];
}

#endif /* RNG_H_ */
