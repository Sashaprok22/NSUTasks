#include <stdio.h>
#include <string.h>

#define MAX_OPERATIONS 300000

typedef struct Node_s {
    int key;
    int height;
    struct Node_s *left;
    struct Node_s *right;
} Node;

Node nodes[MAX_OPERATIONS];
int nodesCount = 0;

int height(Node *node) {
    return node == NULL ? 0 : node->height;
}

void updateHeight(Node *node) {
    int l = height(node->left);
    int r = height(node->right);

    node->height = (l > r ? l : r) + 1;
}

int balanceFactor(Node *node) {
    return height(node->left) - height(node->right);
}

Node *rotateRight(Node *node) {
    Node *left = node->left;
    node->left = left->right;
    left->right = node;

    updateHeight(node);
    updateHeight(left);

    return left;
}

Node *rotateLeft(Node *node) {
    Node *right = node->right;
    node->right = right->left;
    right->left = node;

    updateHeight(node);
    updateHeight(right);

    return right;
}

Node *balance(Node *node) {
    updateHeight(node);
    int diff = balanceFactor(node);

    if (diff > 1) {
        if (balanceFactor(node->left) < 0)
            node->left = rotateLeft(node->left);

        return rotateRight(node);
    }

    if (diff < -1) {
        if (balanceFactor(node->right) > 0)
            node->right = rotateRight(node->right);

        return rotateLeft(node);
    }

    return node;
}

Node *insert(Node *node, int key, int *added) {
    if (node == NULL) {
        Node *newNode = &nodes[nodesCount++];

        newNode->key = key;
        newNode->height = 1;
        newNode->left = NULL;
        newNode->right = NULL;

        *added = 1;

        return newNode;
    }

    if (key < node->key)
        node->left = insert(node->left, key, added);
    else if (key > node->key)
        node->right = insert(node->right, key, added);
    else return node;

    return balance(node);
}

Node *removeNode(Node *node, int key, int *removed) {
    if (node == NULL) return NULL;

    if (key < node->key)
        node->left = removeNode(node->left, key, removed);
    else if (key > node->key)
        node->right = removeNode(node->right, key, removed);
    else {
        *removed = 1;

        if (node->left == NULL) return node->right;
        if (node->right == NULL) return node->left;

        Node *min = node->right;
        while (min->left != NULL) min = min->left;

        node->key = min->key;
        node->right = removeNode(node->right, min->key, removed);
    }

    return balance(node);
}

Node *lowerBound(Node *node, int key) {
    Node *result = NULL;

    while (node != NULL) {
        if (node->key >= key) {
            result = node;

            if (node->key == key) break;

            node = node->left;
        }
        else node = node->right;
    }

    return result;
}

int main() {
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);

    int m;
    scanf("%d", &m);

    Node *root = NULL;

    for (int i = 0; i < m; ++i) {
        char operation[7];
        int key;

        scanf("%6s %d", operation, &key);

        if (strcmp(operation, "add") == 0) {
            int added = 0;

            root = insert(root, key, &added);
            printf("%s\n", added ? "added" : "dupe");
        }
        else if (strcmp(operation, "remove") == 0) {
            int removed = 0;

            root = removeNode(root, key, &removed);
            printf("%s\n", removed ? "removed" : "miss");
        }
        else {
            Node *result = lowerBound(root, key);

            if (result == NULL) printf("###\n");
            else printf("%d\n", result->key);
        }
    }

    return 0;
}
