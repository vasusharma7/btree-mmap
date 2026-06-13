#include "bptree.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ITEMS 100000

/**
 * profiling_test:
 * Measures the performance of sequential vs random inserts and searches.
 */
void profiling_test() {
  Node *root = NULL;
  clock_t start, end;
  double cpu_time_used;

  printf("--- B+ Tree Performance Profiling ---\n");
  printf("Items: %d\n\n", NUM_ITEMS);

  // 1. Sequential Insertion
  start = clock();
  for (int i = 0; i < NUM_ITEMS; i++) {
    root = insert(root, i, i);
  }
  end = clock();
  cpu_time_used = ((double)(end - start)) / CLOCKS_PER_SEC;
  printf("Sequential Insertion: %f seconds (%f ops/sec)\n", cpu_time_used,
         NUM_ITEMS / cpu_time_used);

  // 2. Sequential Lookup
  start = clock();
  for (int i = 0; i < NUM_ITEMS; i++) {
    if (find(root, i, false) == -1) {
      printf("Error: Key %d not found during sequential lookup!\n", i);
    }
  }
  end = clock();
  cpu_time_used = ((double)(end - start)) / CLOCKS_PER_SEC;
  printf("Sequential Lookup:    %f seconds (%f ops/sec)\n\n", cpu_time_used,
         NUM_ITEMS / cpu_time_used);

  // Note: We'll create a new tree for random tests to avoid skewed results
  Node *random_root = NULL;
  int *random_keys = malloc(NUM_ITEMS * sizeof(int));
  for (int i = 0; i < NUM_ITEMS; i++)
    random_keys[i] = i;

  // Shuffle keys for random insertion
  for (int i = 0; i < NUM_ITEMS; i++) {
    // Fisher-Yates shuffle algorithm
    int j = i + rand() / (RAND_MAX / (NUM_ITEMS - i) + 1);
    int t = random_keys[j];
    random_keys[j] = random_keys[i];
    random_keys[i] = t;
  }

  // 3. Random Insertion
  start = clock();
  for (int i = 0; i < NUM_ITEMS; i++) {
    random_root = insert(random_root, random_keys[i], random_keys[i]);
  }
  end = clock();
  cpu_time_used = ((double)(end - start)) / CLOCKS_PER_SEC;
  printf("Random Insertion:     %f seconds (%f ops/sec)\n", cpu_time_used,
         NUM_ITEMS / cpu_time_used);

  // 4. Random Lookup
  start = clock();
  for (int i = 0; i < NUM_ITEMS; i++) {
    if (find(random_root, random_keys[i], false) == -1) {
      printf("Error: Key %d not found during random lookup!\n", random_keys[i]);
    }
  }
  end = clock();
  cpu_time_used = ((double)(end - start)) / CLOCKS_PER_SEC;
  printf("Random Lookup:        %f seconds (%f ops/sec)\n", cpu_time_used,
         NUM_ITEMS / cpu_time_used);

  free(random_keys);
}

int main() {
  // Seed random for reproducible/consistent runs (or leave it random)
  srand(42);

  profiling_test();

  return 0;
}
