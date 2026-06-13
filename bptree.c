#include "bptree.h"
#include <string.h>

/** forward declarations */
Node *insert_into_parent(Node *root, Node *left, int key, Node *right);
Node *insert_into_node_after_splitting(Node *root, Node *parent, int left_index,
                                       int key, Node *right);
Node *find_leaf(Node *root, int key, bool verbose);
int get_left_index(Node *parent, Node *left);

/**
 * UTILITY FUNCTIONS
 *
 * These helper functions handle common tasks like node creation,
 * finding the appropriate leaf, and basic array manipulations.
 */

/**
 * make_node:
 * Allocates and initializes a new Node structure.
 */
Node *make_node(void) {
  Node *new_node = malloc(sizeof(Node));
  if (new_node == NULL) {
    perror("Node creation");
    exit(EXIT_FAILURE);
  }
  new_node->keys = malloc((ORDER - 1) * sizeof(int));
  if (new_node->keys == NULL) {
    perror("New node keys array");
    exit(EXIT_FAILURE);
  }
  // internal nodes can have ORDER pointers, leaf nodes use the last slot for
  // 'next'
  new_node->pointers = malloc(ORDER * sizeof(void *));
  if (new_node->pointers == NULL) {
    perror("New node pointers array");
    exit(EXIT_FAILURE);
  }
  new_node->is_leaf = false;
  new_node->num_keys = 0;
  new_node->parent = NULL;
  return new_node;
}

/**
 * make_leaf:
 * Specialized version of make_node that sets is_leaf to true.
 */
Node *make_leaf(void) {
  Node *leaf = make_node();
  leaf->is_leaf = true;
  return leaf;
}

/**
 * find_leaf:
 * Traverses the tree from 'root' to find the leaf node that should contain
 * 'key'.
 */
Node *find_leaf(Node *root, int key, bool verbose) {
  if (root == NULL) {
    if (verbose)
      printf("Empty tree.\n");
    return root;
  }
  Node *c = root;
  while (!c->is_leaf) {
    if (verbose) {
      printf("[Internal Node] searching for key %d: ", key);
      for (int i = 0; i < c->num_keys; i++) {
        printf("%d ", c->keys[i]);
      }
      printf("\n");
    }
    int i = 0;
    while (i < c->num_keys) {
      if (key >= c->keys[i])
        i++;
      else
        break;
    }
    if (verbose)
      printf("Going down pointer index %d\n", i);
    c = (Node *)c->pointers[i];
  }
  return c;
}

/**
 * find:
 * Searches for 'key' in the tree and returns its associated value.
 * In this implementation, value is just the key itself (identity map)
 * for simplicity, or we can assume keys[i] maps to pointers[i] as data.
 */
int find(Node *root, int key, bool verbose) {
  Node *l = find_leaf(root, key, verbose);
  if (l == NULL)
    return -1;
  for (int i = 0; i < l->num_keys; i++) {
    if (l->keys[i] == key)
      return (int)(size_t)l->pointers[i];
  }
  return -1;
}

/* --------------------------------------------------------------------------
 *  INSERTION LOGIC
 * --------------------------------------------------------------------------
 */

/**
 * get_left_index:
 * Finds the index of the parent's pointer that points to 'left'.
 */
int get_left_index(Node *parent, Node *left) {
  int left_index = 0;
  while (left_index <= parent->num_keys && parent->pointers[left_index] != left)
    left_index++;
  return left_index;
}

/**
 * insert_into_leaf:
 * Inserts a new key and pointer into a leaf node and returns the leaf.
 */
Node *insert_into_leaf(Node *leaf, int key, int value) {
  int insertion_point = 0;
  while (insertion_point < leaf->num_keys && leaf->keys[insertion_point] < key)
    insertion_point++;

  for (int i = leaf->num_keys; i > insertion_point; i--) {
    leaf->keys[i] = leaf->keys[i - 1];
    leaf->pointers[i] = leaf->pointers[i - 1];
  }
  leaf->keys[insertion_point] = key;
  leaf->pointers[insertion_point] = (void *)(size_t)value;
  leaf->num_keys++;
  return leaf;
}

/**
 * insert_into_leaf_after_splitting:
 * When a leaf is full, we split it into two, redistribute keys,
 * and then propagate the split upwards to the parent.
 */
Node *insert_into_leaf_after_splitting(Node *root, Node *leaf, int key,
                                       int value) {
  Node *new_leaf = make_leaf();
  int *temp_keys = malloc(ORDER * sizeof(int));
  void **temp_pointers = malloc(ORDER * sizeof(void *));

  int insertion_index = 0;
  while (insertion_index < ORDER - 1 && leaf->keys[insertion_index] < key)
    insertion_index++;

  for (int i = 0, j = 0; i < leaf->num_keys; i++, j++) {
    if (j == insertion_index)
      j++;
    temp_keys[j] = leaf->keys[i];
    temp_pointers[j] = leaf->pointers[i];
  }
  temp_keys[insertion_index] = key;
  temp_pointers[insertion_index] = (void *)(size_t)value;

  leaf->num_keys = 0;
  int split = (ORDER % 2 == 0) ? (ORDER / 2) : ((ORDER + 1) / 2);

  for (int i = 0; i < split; i++) {
    leaf->pointers[i] = temp_pointers[i];
    leaf->keys[i] = temp_keys[i];
    leaf->num_keys++;
  }

  for (int i = split, j = 0; i < ORDER; i++, j++) {
    new_leaf->pointers[j] = temp_pointers[i];
    new_leaf->keys[j] = temp_keys[i];
    new_leaf->num_keys++;
  }

  free(temp_pointers);
  free(temp_keys);

  new_leaf->pointers[ORDER - 1] = leaf->pointers[ORDER - 1];
  leaf->pointers[ORDER - 1] = new_leaf;

  for (int i = leaf->num_keys; i < ORDER - 1; i++)
    leaf->pointers[i] = NULL;
  for (int i = new_leaf->num_keys; i < ORDER - 1; i++)
    new_leaf->pointers[i] = NULL;

  new_leaf->parent = leaf->parent;
  int new_key = new_leaf->keys[0];

  // Propagate the shift/new key up into the parent node
  return insert_into_parent(root, leaf, new_key, new_leaf);
}

/**
 * insert_into_node:
 * Helper for internal nodes: inserts a key and pointer into an internal node.
 */
Node *insert_into_node(Node *root, Node *n, int left_index, int key,
                       Node *right) {
  for (int i = n->num_keys; i > left_index; i--) {
    n->pointers[i + 1] = n->pointers[i];
    n->keys[i] = n->keys[i - 1];
  }
  n->pointers[left_index + 1] = right;
  n->keys[left_index] = key;
  n->num_keys++;
  return root;
}

/**
 * insert_into_parent:
 * Handles the logic after a child node has split.
 * Either inserts the split key into the parent or triggers another split.
 */
Node *insert_into_parent(Node *root, Node *left, int key, Node *right) {
  Node *parent = left->parent;
  if (parent == NULL) {
    // We split the old root, need a new root
    Node *new_root = make_node();
    new_root->keys[0] = key;
    new_root->pointers[0] = left;
    new_root->pointers[1] = right;
    new_root->num_keys++;
    new_root->parent = NULL;
    left->parent = new_root;
    right->parent = new_root;
    return new_root;
  }
  int left_index = get_left_index(parent, left);
  if (parent->num_keys < ORDER - 1) {
    return insert_into_node(root, parent, left_index, key, right);
  }
  return insert_into_node_after_splitting(root, parent, left_index, key, right);
}

/**
 * insert_into_node_after_splitting:
 * Handles internal node splitting when it overflows.
 */
Node *insert_into_node_after_splitting(Node *root, Node *old_node,
                                       int left_index, int key, Node *right) {
  int i, j;
  Node *new_node = make_node();
  int *temp_keys = malloc(ORDER * sizeof(int));
  void **temp_pointers = malloc((ORDER + 1) * sizeof(void *));

  for (i = 0, j = 0; i < old_node->num_keys + 1; i++, j++) {
    if (j == left_index + 1)
      j++;
    temp_pointers[j] = old_node->pointers[i];
  }
  for (i = 0, j = 0; i < old_node->num_keys; i++, j++) {
    if (j == left_index)
      j++;
    temp_keys[j] = old_node->keys[i];
  }
  temp_pointers[left_index + 1] = right;
  temp_keys[left_index] = key;

  int split = (ORDER % 2 == 0) ? (ORDER / 2) : ((ORDER + 1) / 2);
  old_node->num_keys = 0;
  for (i = 0; i < split - 1; i++) {
    old_node->pointers[i] = temp_pointers[i];
    old_node->keys[i] = temp_keys[i];
    old_node->num_keys++;
  }
  old_node->pointers[i] = temp_pointers[i];
  int k_prime = temp_keys[split - 1]; // This key will move up to parent

  for (i = split, j = 0; i < ORDER; i++, j++) {
    new_node->pointers[j] = temp_pointers[i];
    new_node->keys[j] = temp_keys[i];
    new_node->num_keys++;
  }
  new_node->pointers[j] = temp_pointers[i];
  free(temp_pointers);
  free(temp_keys);

  new_node->parent = old_node->parent;
  for (i = 0; i <= new_node->num_keys; i++) {
    Node *child = (Node *)new_node->pointers[i];
    child->parent = new_node;
  }

  return insert_into_parent(root, old_node, k_prime, new_node);
}

/**
 * insert:
 * The main "entry point" for adding data to our B+ tree.
 */
Node *insert(Node *root, int key, int value) {
  // If key already exists, just return (no duplicates for now)
  if (find(root, key, false) != -1)
    return root;

  // 1. If tree is empty, create a root
  if (root == NULL) {
    Node *n = make_leaf();
    n->keys[0] = key;
    n->pointers[0] = (void *)(size_t)value;
    n->pointers[ORDER - 1] = NULL;
    n->parent = NULL;
    n->num_keys++;
    return n;
  }

  // 2. Find leaf to insert into
  Node *leaf = find_leaf(root, key, false);

  // 3. Leaf has room? Easy insert.
  if (leaf->num_keys < ORDER - 1) {
    return insert_into_leaf(leaf, key, value), root;
  }

  // 4. Leaf is full, must split.
  return insert_into_leaf_after_splitting(root, leaf, key, value);
}

/* --------------------------------------------------------------------------
 *  VISUALIZATION / PRINTING
 * --------------------------------------------------------------------------
 */

/**
 * print_tree:
 * Level-order traversal for a "pretty" tree output.
 */
void print_tree(Node *root) {
  if (root == NULL) {
    printf("Empty tree.\n");
    return;
  }
  Node *queue[1024];
  int head = 0, tail = 0;
  queue[tail++] = root;

  int current_level_count = 1;
  int next_level_count = 0;

  while (head < tail) {
    Node *n = queue[head++];
    current_level_count--;

    printf("[");
    for (int i = 0; i < n->num_keys; i++) {
      printf("%d", n->keys[i]);
      if (i < n->num_keys - 1)
        printf(" ");
    }
    printf("] ");

    if (!n->is_leaf) {
      for (int i = 0; i <= n->num_keys; i++) {
        queue[tail++] = n->pointers[i];
        next_level_count++;
      }
    }
    if (current_level_count == 0) {
      printf("\n");
      current_level_count = next_level_count;
      next_level_count = 0;
    }
  }
}

/**
 * get_tree_height:
 * Calculates the height of the tree by traversing down the leftmost child.
 */
int get_tree_height(Node *root) {
  if (root == NULL)
    return 0;
  int height = 0;
  Node *c = root;
  while (c != NULL) {
    height++;
    if (c->is_leaf)
      break;
    c = c->pointers[0];
  }
  return height;
}

/**
 * count_total_nodes:
 * Counts every node in the tree using a simple recursive traversal.
 */
long count_total_nodes(Node *root) {
  if (root == NULL)
    return 0;
  if (root->is_leaf)
    return 1;
  long count = 1; // Count the current internal node
  for (int i = 0; i <= root->num_keys; i++) {
    count += count_total_nodes(root->pointers[i]);
  }
  return count;
}
