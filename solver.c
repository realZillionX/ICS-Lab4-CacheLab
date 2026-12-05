/*
 * solver.c - Cache Lab Bonus: reverse-engineer a mystery cache.
 * solve() is called once per mystery cache. See solver.h and README.md.
 */
#include "solver.h"

/*
 * Check whether loading count distinct blocks at stride (1u << shift)
 * leaves all count blocks resident in the cache (second pass all hits).
 */
static int all_resident(int count, int shift)
{
    int j;

    cache_flush();
    for (j = 0; j < count; j++)
        cache_load((uint32_t)j << shift);
    for (j = 0; j < count; j++) {
        if (!cache_load((uint32_t)j << shift))
            return 0;
    }
    return 1;
}

void solve(void)
{
    int b = 0;
    int s = 1;
    int E = 1;
    int write_allocate;
    int policy = POLICY_LRU;
    int k, t;

    /* 1. Block offset bits b (3..7): first power-of-two offset that misses. */
    cache_flush();
    cache_load(0);
    while (b < 31 && cache_load(1u << b))
        b++;

    /* 2. Write-allocate policy: does a store miss bring block 0 into cache? */
    cache_flush();
    cache_store(0);
    write_allocate = cache_load(0) ? 1 : 0;

    /*
     * 3. Associativity E (in {1, 2, 3, 4, 5, 6, 8, 12, 16}):
     *    Since s <= 9, stride 2^(b + 9) places every block in set 0 with
     *    distinct tags. For k <= E, invalid lines are filled without eviction;
     *    at k = E + 1, the pigeonhole principle guarantees an eviction and a
     *    second-pass miss under every policy (including RANDOM).
     */
    for (k = 1; k <= 17; k++) {
        if (!all_resident(k, b + 9)) {
            E = k - 1;
            break;
        }
    }

    /*
     * 4. Set index bits s (1..9):
     *    Probe E + 1 blocks at stride 2^(b + t) for t = 1..9.
     *    For t < s, at most floor(E / 2^(s - t)) + 1 <= E blocks map to any
     *    single set, so no eviction occurs. At t == s, all E + 1 blocks map
     *    to set 0 and force an eviction.
     */
    for (t = 1; t <= 9; t++) {
        if (!all_resident(E + 1, b + t)) {
            s = t;
            break;
        }
    }

    /*
     * 5. Replacement policy (LRU, FIFO, RANDOM) when E > 1:
     *    Fill set 0 with blocks 0..E-1, hit block 0 again, then load block E.
     *    - LRU promotes block 0 on hit and deterministically evicts block 1
     *      (block 0 hits, block 1 misses).
     *    - FIFO ignores hits and deterministically evicts block 0
     *      (block 0 misses).
     *    - RANDOM evicts uniformly among E lines; across 80 trials, the chance
     *      of matching LRU or FIFO every time is <= 2 * 2^-80.
     */
    if (E > 1) {
        int shift = b + s;
        int always_lru = 1;
        int always_fifo = 1;

        for (t = 0; t < 80; t++) {
            int h0, h1;

            cache_flush();
            for (k = 0; k < E; k++)
                cache_load((uint32_t)k << shift);
            cache_load(0);
            cache_load((uint32_t)E << shift);

            h0 = cache_load(0);
            if (!h0) {
                always_lru = 0;
            } else {
                always_fifo = 0;
                h1 = cache_load(1u << shift);
                if (h1)
                    always_lru = 0;
            }
            if (!always_lru && !always_fifo)
                break;
        }

        if (always_lru)
            policy = POLICY_LRU;
        else if (always_fifo)
            policy = POLICY_FIFO;
        else
            policy = POLICY_RANDOM;
    }

    report(b, s, E, policy, write_allocate);
}
