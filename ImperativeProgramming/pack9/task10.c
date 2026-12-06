#pragma GCC optimize("O3")

#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <immintrin.h>

#define MAX_ELEMENTS 64

static inline uint32_t xorwow(uint32_t state[5]) {
    uint32_t s, t = state[3];
    t ^= t >> 2;
    t ^= t << 1;
    state[3] = state[2];
    state[2] = state[1];
    state[1] = s = state[0];
    t ^= s;
    t ^= s << 4;
    state[0] = t;
    return t + (state[4] += 362437);
}

static void scalar_insertion(uint64_t *a, int n) {
    for (int i = 1; i < n; ++i) {
        uint64_t x = a[i];
        int j = i;
        while (j > 0 && a[j - 1] > x) {
            a[j] = a[j - 1];
            --j;
        }
        a[j] = x;
    }
}

__attribute__((target("avx2")))
static void avx2_bitonic_sort(uint64_t *a, int n) {
    for (int k = 2; k <= n; k <<= 1) {
        for (int j = k >> 1; j > 0; j >>= 1) {
            if (j >= 4) {
                for (int base = 0; base < n; base += 2 * j) {
                    int ascending = !(base & k);
                    for (int p = base; p < base + j; p += 4) {
                        __m256i x = _mm256_loadu_si256((const __m256i *)(const void *)(a + p));
                        __m256i y = _mm256_loadu_si256((const __m256i *)(const void *)(a + p + j));
                        __m256i gt = _mm256_cmpgt_epi64(x, y);
                        __m256i lo = _mm256_blendv_epi8(x, y, gt);
                        __m256i hi = _mm256_blendv_epi8(y, x, gt);
                        if (ascending) {
                            _mm256_storeu_si256((__m256i *)(void *)(a + p), lo);
                            _mm256_storeu_si256((__m256i *)(void *)(a + p + j), hi);
                        } else {
                            _mm256_storeu_si256((__m256i *)(void *)(a + p), hi);
                            _mm256_storeu_si256((__m256i *)(void *)(a + p + j), lo);
                        }
                    }
                }
            } else {
                for (int base = 0; base < n; base += 4) {
                    __m256i x = _mm256_loadu_si256((const __m256i *)(const void *)(a + base));
                    __m256i y = (j == 2)
                        ? _mm256_permute4x64_epi64(x, 0x4e)
                        : _mm256_permute4x64_epi64(x, 0xb1);
                    __m256i gt = _mm256_cmpgt_epi64(x, y);
                    __m256i lo = _mm256_blendv_epi8(x, y, gt);
                    __m256i hi = _mm256_blendv_epi8(y, x, gt);
                    __m256i z;
                    if (j == 2) {
                        z = (base & k)
                            ? _mm256_blend_epi32(lo, hi, 0x0f)
                            : _mm256_blend_epi32(lo, hi, 0xf0);
                    } else if (k == 2) {
                        z = _mm256_blend_epi32(lo, hi, 0x3c);
                    } else {
                        z = (base & k)
                            ? _mm256_blend_epi32(lo, hi, 0x33)
                            : _mm256_blend_epi32(lo, hi, 0xcc);
                    }
                    _mm256_storeu_si256((__m256i *)(void *)(a + base), z);
                }
            }
        }
    }
}

int main(void) {
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);

    int Q;
    scanf("%d", &Q);

    for (int tc = 0; tc < Q; ++tc) {
        int n, rounds;
        scanf("%d %d", &n, &rounds);

        uint32_t state[5];
        for (int i = 0; i < 5; ++i) scanf("%x", &state[i]);

        uint64_t a[MAX_ELEMENTS];
        for (int i = 0; i < n; ++i) {
            uint32_t v;
            scanf("%d", &v);
            a[i] = v;
        }
        if (n > 1) {
            int padded = 1;
            while (padded < n) padded <<= 1;
            for (int r = 0; r < rounds; ++r) {
                for (int i = 0; i < n; ++i) {
                    uint64_t key = xorwow(state) & UINT32_C(0x3fffffff);
                    a[i] = (key << 32) | (uint32_t)a[i];
                }
                if (padded >= 4) {
                    for (int i = n; i < padded; ++i) a[i] = INT64_MAX;
                    avx2_bitonic_sort(a, padded);
                }
            }
        }
        for (int i = 0; i < n; ++i) printf("%d ", (uint32_t)a[i]);
        printf("\n");
    }
    return 0;
}
