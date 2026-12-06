#include <stdio.h>

#define MAX_ELEMENTS 100

typedef struct Node_s {
    int value;
    struct Node_s *next;
} Node;

typedef void (*callback)(void *ctx, int *value);

void arrayForeach(void *ctx, callback func, int *arr, int n) {
    for (int i = 0; i < n; ++i) func(ctx, &arr[i]);
}

void listForeach(void *ctx, callback func, Node *head) {
    while (head != NULL) {
        func(ctx, &head->value);
        head = head->next;
    }
}

void sumEven(void *ctx, int *value) {
    int *sum = (int *)ctx;
    if (*value % 2 == 0) *sum += *value;
}

int main() {
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);

    int n;
    scanf("%d", &n);

    int arr[MAX_ELEMENTS];
    Node nodes[MAX_ELEMENTS];

    for (int i = 0; i < n; ++i) {
        scanf("%d", &arr[i]);
        nodes[i].value = arr[i];
        nodes[i].next = (i + 1 < n) ? &nodes[i + 1] : NULL;
    }

    int arrSum = 0, listSum = 0;

    arrayForeach(&arrSum, sumEven, arr, n);
    listForeach(&listSum, sumEven, &nodes[0]);

    printf("%d %d\n", arrSum, listSum);

    return 0;
}
