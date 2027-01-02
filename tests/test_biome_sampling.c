#include "testing.h"
#include "../finders.h"
#include "../generator.h"

// Yield a fixed sequence of callback results regardless of sample order.
struct SampleResults {
    int values[4];
    int index;
};

static int sample_result(Generator *g, int scale, int x, int y, int z, void *data) {
    (void)g; (void)scale; (void)x; (void)y; (void)z;
    struct SampleResults *s = data;
    return s->index < 4 ? s->values[s->index++] : -1;
}

static int test_biome_sampling() {
    int ret = 0;
    Generator g;
    uint64_t rng;
    setSeed(&rng, 0);
    Range box = {4, -1, -1, 2, 2, 16, 1};

    // A small disk at the origin leaves only one eligible point in this box.
    struct SampleResults miss = {{-1, 0, -1, -1}, 0};
    struct SampleResults hit = {{-1, 1, -1, -1}, 0};
    struct SampleResults empty = {{-1, -1, -1, -1}, 0};
    struct SampleResults cancelled = {{1, -2, -1, -1}, 0};
    ASSERT_EQ(ret, monteCarloBiomes(&g, box, &rng, 0.5, 0.95, sample_result, &miss), 0);
    ASSERT_EQ(ret, monteCarloBiomes(&g, box, &rng, 0.5, 0.95, sample_result, &hit), 1);
    ASSERT_EQ(ret, monteCarloBiomes(&g, box, &rng, 0.5, 0.95, sample_result, &empty), 0);
    ASSERT_EQ(ret, monteCarloBiomes(&g, box, &rng, 0.5, 0.95, sample_result, &cancelled), 0);
    ASSERT_EQ(ret, cancelled.index, 2);

    // Only the two eligible samples count towards coverage.
    struct SampleResults partial = {{1, 0, -1, -1}, 0};
    ASSERT_EQ(ret, monteCarloBiomes(&g, box, &rng, 0.5, 0.95, sample_result, &partial), 1);
    partial.index = 0;
    ASSERT_EQ(ret, monteCarloBiomes(&g, box, &rng, 0.51, 0.95, sample_result, &partial), 0);

    // Meeting the minimum exactly is sufficient.
    struct SampleResults half = {{1, 0, 1, 0}, 0};
    struct SampleResults all = {{1, 1, 1, 1}, 0};
    ASSERT_EQ(ret, monteCarloBiomes(&g, box, &rng, 0.5, 0.95, sample_result, &half), 1);
    ASSERT_EQ(ret, monteCarloBiomes(&g, box, &rng, 1.0, 0.95, sample_result, &all), 1);

    // A larger range samples with replacement and can also exhaust its budget.
    box.sx = box.sz = 8;
    miss.index = 0;
    ASSERT_EQ(ret, monteCarloBiomes(&g, box, &rng, 0.5, 0.95, sample_result, &miss), 0);
    return ret;
}

int main() {
    return test_biome_sampling();
}
