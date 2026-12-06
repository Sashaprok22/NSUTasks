#include <stdio.h>
#include <inttypes.h>

#define TABLE_SIZE (1u << 22)
#define TABLE_MASK (TABLE_SIZE - 1)

uint64_t table[TABLE_SIZE];
int positions[TABLE_SIZE];

uint64_t M, a, b, c;

uint64_t func(uint64_t s) {
    return (s * s * a + s * b + c) % M;
}

uint32_t hash(uint64_t key) {
    key ^= key >> 33;
    key *= 0xff51afd7ed558ccdULL;
    key ^= key >> 33;
    key *= 0xc4ceb9fe1a85ec53ULL;
    key ^= key >> 33;

    return key & TABLE_MASK;
}

int insert(uint64_t key, int pos) {
    uint32_t index = hash(key);

    while (positions[index] != 0) {
        if (table[index] == key) return positions[index] - 1;

        index = (index + 1) & TABLE_MASK;
    }

    table[index] = key;
    positions[index] = pos + 1;

    return -1;
}

int main() {
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);

    scanf("%" SCNu64, &M);
    scanf("%" SCNu64 " %" SCNu64 " %" SCNu64, &a, &b, &c);

    uint64_t state = 1;

    for (int r = 0; ; ++r) {
        int l = insert(state, r);

        if (l != -1) {
            printf("%d %d\n", l, r);
            break;
        }

        state = func(state);
    }

    return 0;
}
