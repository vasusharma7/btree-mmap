#ifndef BPTREE_H
#define BPTREE_H

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

/**
 * B+ Tree Order (Degree)
 *
 * In a B+ tree of order M:
 * - Every node can have at most M pointers (children).
 * - Every node (except root) has at least ceil(M/2) pointers.
 * - Internal nodes store at most M-1 keys.
 * - Leaf nodes store at most M-1 key-value pairs.
 */
#define ORDER 10

/**
 * Node Structure
 *
 * In this implementation, we use a single structure for both leaf and internal
 * nodes to simplify memory management and pointer handling, though they store
 * different data.
 */
typedef struct Node {
  /**
   * pointers:
   * - For internal nodes: pointers to child nodes (at most ORDER).
   * - For leaf nodes: the last pointer (pointers[ORDER-1]) is used to link to
   * the next leaf node.
   */
  void **pointers;

  /**
   * keys:
   * - Sorted array of keys in the node (at most ORDER - 1).
   */
  int *keys;

  /**
   * parent:
   * - Pointer to the parent node, or NULL for the root.
   */
  struct Node *parent;

  /**
   * is_leaf:
   * - True if it's a leaf node, false otherwise.
   */
  bool is_leaf;

  /**
   * num_keys:
   * - Current number of keys in the node.
   */
  int num_keys;

} Node;

/**
 * B+ Tree Operations
 */

// Search for a key in the tree and return the associated value (or -1 if not
// found) Note: In this simple version, values are just integers.
int find(Node *root, int key, bool verbose);

// Insert a key-value pair into the tree
Node *insert(Node *root, int key, int value);

// Print the entire tree (for visualization)
void print_tree(Node *root);

// Returns the height of the tree (root to leaf)
int get_tree_height(Node *root);

// Returns the total number of nodes in the tree
long count_total_nodes(Node *root);

#endif // BPTREE_H
