#ifndef BTREE_H
#define BTREE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_KEYS 3
#define MIN_KEYS 1
#define MAX_CHILDREN 4
#define KEY_MAX_LEN 6

typedef struct BTreeNode {
    int num_keys;
    char keys[MAX_KEYS][KEY_MAX_LEN + 1];
    double values[MAX_KEYS];
    struct BTreeNode* children[MAX_CHILDREN];
    bool is_leaf;
} BTreeNode;

typedef struct {
    BTreeNode* root;
} BTree;

BTree* btree_create(void);
BTreeNode* btree_create_node(bool is_leaf);
bool btree_search(BTreeNode* node, const char* key, double* value);
void btree_insert(BTree* tree, const char* key, double value);
bool btree_delete(BTree* tree, const char* key);  
void btree_print_to_file(BTreeNode* node, int level, FILE* output);  
void btree_destroy(BTreeNode* node);

#endif