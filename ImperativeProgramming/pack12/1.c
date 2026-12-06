#include <stdio.h>
#include <stdint.h>

#define MAX_ELEMENTS 500000

typedef struct Node_s {
    int32_t key;
    int count;
    struct Node_s *left;
    struct Node_s *right;
} Node;

Node nodes[MAX_ELEMENTS];
int nodesCount = 0;
int32_t arr[MAX_ELEMENTS];

uint32_t randNum() {
    static uint32_t state = 123456789U;

    state ^= state << 13;
    state ^= state >> 17;
    state ^= state << 5;

    return state;
}

void shuffle(int32_t *arr, int n) {
    for (int i = n - 1; i > 0; --i) {
        int j = randNum() % (i + 1);

        int32_t temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

Node *insert(Node *node, int32_t key) {
    if (node == NULL) {
        Node *newNode = &nodes[nodesCount++];

        newNode->key = key;
        newNode->count = 1;
        newNode->left = NULL;
        newNode->right = NULL;

        return newNode;
    }

    if (key < node->key) node->left = insert(node->left, key);
    else if (key > node->key) node->right = insert(node->right, key);
    else ++node->count;

    return node;
}

void treeForeach(Node *node, int *pos) {
    if (node == NULL) return;

    treeForeach(node->left, pos);

    for (int i = 0; i < node->count; ++i)
        arr[(*pos)++] = node->key;

    treeForeach(node->right, pos);
}

int main() {
    freopen("input.txt", "rb", stdin);
    freopen("output.txt", "wb", stdout);

    int32_t n;
    fread(&n, sizeof(int32_t), 1, stdin);
    fread(arr, sizeof(int32_t), n, stdin);

    shuffle(arr, n);

    Node *root = NULL;

    for (int i = 0; i < n; ++i)
        root = insert(root, arr[i]);

    int pos = 0;
    treeForeach(root, &pos);

    fwrite(arr, sizeof(int32_t), n, stdout);

    return 0;
}
