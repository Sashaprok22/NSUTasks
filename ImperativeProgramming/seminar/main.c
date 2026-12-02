#include <stdio.h>

void radixSort(int *arr, int size) {
    for (int shift = 0; shift < 32; shift += 8) {
        int count[0xFF + 1] = {0};

        for (int i = 0; i < size; ++i) {
            int digit = (arr[i] >> shift);
            ++count[digit];
        }

        int pos = 0;
        for (int digit = 0; digit < 0xFF; ++digit) {
            pos += count[digit];
            count[digit] = pos;
        }

        int output[size];
        for (int i = 0; i < size; ++i) {
            int digit = (arr[i] >> shift) & 0xFF;
            output[count[digit]-- - 1] = arr[i];
        }

        for (int i = 0; i < size; ++i) arr[i] = output[i];
    }
}

int main() {
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);

    int size;
    scanf("%d", &size);

    int arr[size];
    for (int i = 0; i < size; ++i) scanf("%d", &arr[i]);
    radixSort(arr, size);
    for (int i = 0; i < size; ++i) printf("%d ", arr[i]);

    return 0;
}