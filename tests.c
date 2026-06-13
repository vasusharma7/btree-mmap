#include "bptree.h"
#include <stdio.h>
#include <stdlib.h>
#include <sys/resource.h>
#include <time.h>

#define NUM_ITEMS 10000000

/**
 * get_page_faults:
 * Returns the current number of minor page faults for this process.
 * A minor page fault happens when the OS has to map a virtual address to a
 * physical one—this happens much more frequently during random access.
 */
long get_page_faults() {
  struct rusage usage;
  getrusage(RUSAGE_SELF, &usage);
  return usage.ru_minflt;
}

/**
 * profiling_test:
 * Measures the performance and page faults of sequential vs random operations.
 */
void profiling_test() {
  Node *root = NULL;
  clock_t start, end;
  double cpu_time_used;
  long faults_start, faults_end;

  printf("--- B+ Tree Performance Profiling ---\n");
  printf("Items: %d\n\n", NUM_ITEMS);

  // Random tests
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

  // 1. Random Insertion
  faults_start = get_page_faults();
  start = clock();
  for (int i = 0; i < NUM_ITEMS; i++) {
    random_root = insert(random_root, random_keys[i], random_keys[i]);
  }
  end = clock();
  faults_end = get_page_faults();
  cpu_time_used = ((double)(end - start)) / CLOCKS_PER_SEC;
  printf("Random Insertion:\n");
  printf("  Time:               %f seconds (%0.2f ops/sec)\n", cpu_time_used,
         NUM_ITEMS / cpu_time_used);
  printf("  Minor Page Faults:  %ld\n", faults_end - faults_start);
  printf("  Tree Height:        %d\n", get_tree_height(random_root));
  printf("  Total Nodes:        %ld\n", count_total_nodes(random_root));
  printf("\n");

  // 2. Sequential Insertion
  faults_start = get_page_faults();
  start = clock();
  for (int i = 0; i < NUM_ITEMS; i++) {
    root = insert(root, i, i);
  }
  end = clock();
  faults_end = get_page_faults();
  cpu_time_used = ((double)(end - start)) / CLOCKS_PER_SEC;
  printf("Sequential Insertion:\n");
  printf("  Time:               %f seconds (%0.2f ops/sec)\n", cpu_time_used,
         NUM_ITEMS / cpu_time_used);
  printf("  Minor Page Faults:  %ld\n", faults_end - faults_start);
  printf("  Tree Height:        %d\n", get_tree_height(root));
  printf("  Total Nodes:        %ld\n", count_total_nodes(root));
  printf("\n");

  // 3. Sequential Lookup
  faults_start = get_page_faults();
  start = clock();
  for (int i = 0; i < NUM_ITEMS; i++) {
    if (find(root, i, false) == -1) {
      printf("Error: Key %d not found during sequential lookup!\n", i);
    }
  }
  end = clock();
  faults_end = get_page_faults();
  cpu_time_used = ((double)(end - start)) / CLOCKS_PER_SEC;
  printf("Sequential Lookup:\n");
  printf("  Time:               %f seconds (%0.2f ops/sec)\n", cpu_time_used,
         NUM_ITEMS / cpu_time_used);
  printf("  Minor Page Faults:  %ld\n\n", faults_end - faults_start);

  // 4. Random Lookup
  faults_start = get_page_faults();
  start = clock();
  for (int i = 0; i < NUM_ITEMS; i++) {
    if (find(random_root, random_keys[i], false) == -1) {
      printf("Error: Key %d not found during random lookup!\n", random_keys[i]);
    }
  }
  end = clock();
  faults_end = get_page_faults();
  cpu_time_used = ((double)(end - start)) / CLOCKS_PER_SEC;
  printf("Random Lookup:\n");
  printf("  Time:               %f seconds (%0.2f ops/sec)\n", cpu_time_used,
         NUM_ITEMS / cpu_time_used);
  printf("  Minor Page Faults:  %ld\n\n", faults_end - faults_start);

  free(random_keys);
}

int main() {
  // Seed random for reproducible/consistent runs (or leave it random)
  srand(42);

  profiling_test();

  return 0;
}
