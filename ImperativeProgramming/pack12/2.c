
#include <stdio.h>
#include <stdlib.h>
#include <inttypes.h>

#define MAX_OPERATIONS 300000

typedef union Slot_s {
    double value;
    union Slot_s *next;
} Slot;

typedef struct MyDoubleHeap_s {
    Slot *slots;
    Slot *head;
} MyDoubleHeap;

double *requests[MAX_OPERATIONS];

MyDoubleHeap initAllocator(int slotsCount) {
    MyDoubleHeap heap;
    heap.slots = malloc(slotsCount * sizeof(Slot));
    heap.head = NULL;

    if (heap.slots == NULL) return heap;

    for (int i = 0; i < slotsCount - 1; ++i)
        heap.slots[i].next = &heap.slots[i + 1];

    heap.slots[slotsCount - 1].next = NULL;
    heap.head = heap.slots;

    return heap;
}

double *allocDouble(MyDoubleHeap *heap) {
    if (heap->head == NULL) return NULL;

    Slot *slot = heap->head;
    heap->head = slot->next;

    return &slot->value;
}

void freeDouble(MyDoubleHeap *heap, double *ptr) {
    Slot *slot = (Slot *)ptr;
    slot->next = heap->head;
    heap->head = slot;
}

int main() {
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);

    int n, q;
    scanf("%d %d", &n, &q);

    MyDoubleHeap heap = initAllocator(n);
    if (heap.slots == NULL) return 1;

    for (int i = 0; i < q; ++i) {
        int t;
        scanf("%d", &t);

        if (t == 0) {
            double value;
            scanf("%lf", &value);

            requests[i] = allocDouble(&heap);

            if (requests[i] != NULL) *requests[i] = value;

            printf("%p\n", requests[i]);
        }
        else {
            int k;
            scanf("%d", &k);

            if (t == 1) freeDouble(&heap, requests[k]);
            else printf("%0.5lf\n", *requests[k]);
        }
    }

    free(heap.slots);

    return 0;
}
