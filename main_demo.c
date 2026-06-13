#include "bptree.h"
#include <stdio.h>

/**
 * main:
 * Demonstration of tree operations with visualization.
 */
int main() {
  Node *root = NULL;
  int keys[] = {10, 20, 5, 6, 12, 30, 7, 17};
  int n = sizeof(keys) / sizeof(keys[0]);

  printf("--- B+ Tree Functional Demo ---\n\n");
  for (int i = 0; i < n; i++) {
    printf("Inserting %d...\n", keys[i]);
    root = insert(root, keys[i], keys[i]);
  }

  printf("\nFinal Tree Structure:\n");
  print_tree(root);

  printf("\nValue Preservation Test (after split):\n");
  for (int i = 0; i < n; i++) {
    int val = find(root, keys[i], false);
    if (val == keys[i]) {
      printf("Key %d: OK (Value %d preserved)\n", keys[i], val);
    } else {
      printf("Key %d: FAILED (Expected %d, got %d)\n", keys[i], keys[i], val);
    }
  }

  printf("\nSearch Tests:\n");
  int test_keys[] = {10, 15, 30};
  for (int i = 0; i < 3; i++) {
    int val = find(root, test_keys[i], false);
    if (val != -1)
      printf("Key %d found, value: %d\n", test_keys[i], val);
    else
      printf("Key %d not found.\n", test_keys[i]);
  }

  return 0;
}
