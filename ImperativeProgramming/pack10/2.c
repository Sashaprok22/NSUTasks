#include <stdio.h>
#include <stdlib.h>

typedef struct Arr_s {
  int size;
  int buffer;
  char **values;
} Arr;

Arr arr[1000000];

int main() {
  freopen("input.txt", "r", stdin);
  freopen("output.txt", "w", stdout);

  for (int i = 0; i < 1000000; ++i) {
    arr[i].values = NULL;
    arr[i].size = 0;
    arr[i].buffer = 0;
  }

  int n;
  scanf("%d", &n);

  for (int i = 0; i < n; ++i) {
    int key;
    char *value = (char *)malloc(sizeof(char) * 8);
    scanf("%d %s", &key, value);
    
    Arr *el = &arr[key];
    if (el->size <= 0) {
        el->values = malloc(sizeof(char*) * 2);
        el->buffer = 2;
    } else if (el->size == el->buffer) {
        el->values = realloc(el->values, sizeof(char *) * el->size * 2);
        el->buffer = el->size * 2;
    }

    el->values[el->size++] = value;
  }

  for (int i = 0; i < 1000000; ++i) {
    for (int k = 0; k < arr[i].size; ++k) {
      printf("%d %s\n", i, arr[i].values[k]);
    }
  }

  return 0;
}