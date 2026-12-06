
#include <stdio.h>
#include <inttypes.h>

#define MAX_ELEMENTS 1000000
#define TABLE_SIZE (1u << 21) // В 2 раза больше возможного кол-ва элементов
#define TABLE_MASK (TABLE_SIZE - 1)
#define EMPTY INT32_MIN

int32_t arr[MAX_ELEMENTS];
int32_t table[TABLE_SIZE];

uint32_t hash(uint32_t key) {
    key ^= key >> 16;
    key *= 0x85ebca6bU;
    key ^= key >> 13;
    key *= 0xc2b2ae35U;
    key ^= key >> 16;

    return key & TABLE_MASK;
}

int insert(int32_t value) {
    uint32_t index = hash((uint32_t)value);

    while (table[index] != EMPTY) {
        if (table[index] == value) return 0;
        index = (index + 1) & TABLE_MASK;
    }
    table[index] = value;

    return 1;
}

int main(void) {
    freopen("input.txt", "rb", stdin);
    freopen("output.txt", "wb", stdout);

    int32_t n;
    fread(&n, sizeof(int32_t), 1, stdin);
    fread(arr, sizeof(int32_t), n, stdin);

    for (uint32_t i = 0; i < TABLE_SIZE; ++i) table[i] = EMPTY;

    int32_t count = 0;
    for (int32_t i = 0; i < n; ++i) {
        if (insert(arr[i])) arr[count++] = arr[i];
    }

    fwrite(&count, sizeof(int32_t), 1, stdout);
    fwrite(arr, sizeof(int32_t), count, stdout);

    return 0;
}
