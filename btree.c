#include "btree.h"

BTree* btree_create(void) {
    BTree* tree = (BTree*)malloc(sizeof(BTree));
    tree->root = btree_create_node(true);
    return tree;
}

BTreeNode* btree_create_node(bool is_leaf) {
    BTreeNode* node = (BTreeNode*)malloc(sizeof(BTreeNode));
    node->num_keys = 0;
    node->is_leaf = is_leaf;
    
    for (int i = 0; i < MAX_CHILDREN; i++) {
        node->children[i] = NULL;
    }
    
    for (int i = 0; i < MAX_KEYS; i++) {
        node->keys[i][0] = '\0';
        node->values[i] = 0.0;
    }
    
    return node;
}

bool btree_search(BTreeNode* node, const char* key, double* value) {
    if (node == NULL) return false;
    
    int i = 0;
    while (i < node->num_keys && strcmp(key, node->keys[i]) > 0) {
        i++;
    }
    
    if (i < node->num_keys && strcmp(key, node->keys[i]) == 0) {
        *value = node->values[i];
        return true;
    }
    
    if (node->is_leaf) return false;
    
    return btree_search(node->children[i], key, value);
}

void btree_split_child(BTreeNode* parent, int child_index) {
    BTreeNode* child = parent->children[child_index];
    BTreeNode* new_child = btree_create_node(child->is_leaf);
    
    int mid = MAX_KEYS / 2;  
    
    new_child->num_keys = child->num_keys - mid - 1;
    
    for (int i = 0; i < new_child->num_keys; i++) {
        strcpy(new_child->keys[i], child->keys[mid + 1 + i]);
        new_child->values[i] = child->values[mid + 1 + i];
    }
    
    if (!child->is_leaf) {
        for (int i = 0; i <= new_child->num_keys; i++) {
            new_child->children[i] = child->children[mid + 1 + i];
            child->children[mid + 1 + i] = NULL;
        }
    }
    
    child->num_keys = mid;
    
    for (int i = parent->num_keys; i >= child_index + 1; i--) {
        parent->children[i + 1] = parent->children[i];
    }
    parent->children[child_index + 1] = new_child;
    
    for (int i = parent->num_keys - 1; i >= child_index; i--) {
        strcpy(parent->keys[i + 1], parent->keys[i]);
        parent->values[i + 1] = parent->values[i];
    }
    
    strcpy(parent->keys[child_index], child->keys[mid]);
    parent->values[child_index] = child->values[mid];
    parent->num_keys++;
}

void btree_insert_non_full(BTreeNode* node, const char* key, double value) {
    int i = node->num_keys - 1;
    
    if (node->is_leaf) {
        while (i >= 0 && strcmp(key, node->keys[i]) < 0) {
            strcpy(node->keys[i + 1], node->keys[i]);
            node->values[i + 1] = node->values[i];
            i--;
        }
        i++;
        strcpy(node->keys[i], key);
        node->values[i] = value;
        node->num_keys++;
    } else {
        while (i >= 0 && strcmp(key, node->keys[i]) < 0) {
            i--;
        }
        i++;
        
        if (node->children[i]->num_keys == MAX_KEYS) {
            btree_split_child(node, i);
            if (strcmp(key, node->keys[i]) > 0) {
                i++;
            }
        }
        btree_insert_non_full(node->children[i], key, value);
    }
}

void btree_insert(BTree* tree, const char* key, double value) {
    BTreeNode* root = tree->root;
    
    if (root->num_keys == MAX_KEYS) {
        BTreeNode* new_root = btree_create_node(false);
        new_root->children[0] = root;
        tree->root = new_root;
        btree_split_child(new_root, 0);
        btree_insert_non_full(new_root, key, value);
    } else {
        btree_insert_non_full(root, key, value);
    }
}

void btree_get_predecessor(BTreeNode* node, char* key, double* value) {
    while (!node->is_leaf) {
        node = node->children[node->num_keys];
    }
    strcpy(key, node->keys[node->num_keys - 1]);
    *value = node->values[node->num_keys - 1];
}

void btree_get_successor(BTreeNode* node, char* key, double* value) {
    while (!node->is_leaf) {
        node = node->children[0];
    }
    strcpy(key, node->keys[0]);
    *value = node->values[0];
}

void btree_merge_children(BTreeNode* parent, int child_index) {
    BTreeNode* left = parent->children[child_index];
    BTreeNode* right = parent->children[child_index + 1];
    
    strcpy(left->keys[left->num_keys], parent->keys[child_index]);
    left->values[left->num_keys] = parent->values[child_index];
    left->num_keys++;
    
    for (int i = 0; i < right->num_keys; i++) {
        strcpy(left->keys[left->num_keys + i], right->keys[i]);
        left->values[left->num_keys + i] = right->values[i];
    }

    if (!left->is_leaf) {
        for (int i = 0; i <= right->num_keys; i++) {
            left->children[left->num_keys + i] = right->children[i];
        }
    }
    
    left->num_keys += right->num_keys;

    for (int i = child_index; i < parent->num_keys - 1; i++) {
        strcpy(parent->keys[i], parent->keys[i + 1]);
        parent->values[i] = parent->values[i + 1];
        parent->children[i + 1] = parent->children[i + 2];
    }
    
    parent->num_keys--;
    free(right);
}


void btree_borrow_from_left(BTreeNode* parent, int child_index) {
    BTreeNode* child = parent->children[child_index];
    BTreeNode* left_sibling = parent->children[child_index - 1];
 
    for (int i = child->num_keys - 1; i >= 0; i--) {
        strcpy(child->keys[i + 1], child->keys[i]);
        child->values[i + 1] = child->values[i];
    }
    
    if (!child->is_leaf) {
        for (int i = child->num_keys; i >= 0; i--) {
            child->children[i + 1] = child->children[i];
        }
    }
    
    strcpy(child->keys[0], parent->keys[child_index - 1]);
    child->values[0] = parent->values[child_index - 1];
    child->num_keys++;
    
    strcpy(parent->keys[child_index - 1], left_sibling->keys[left_sibling->num_keys - 1]);
    parent->values[child_index - 1] = left_sibling->values[left_sibling->num_keys - 1];
    
    if (!child->is_leaf) {
        child->children[0] = left_sibling->children[left_sibling->num_keys];
    }
    
    left_sibling->num_keys--;
}

void btree_borrow_from_right(BTreeNode* parent, int child_index) {
    BTreeNode* child = parent->children[child_index];
    BTreeNode* right_sibling = parent->children[child_index + 1];
    
    strcpy(child->keys[child->num_keys], parent->keys[child_index]);
    child->values[child->num_keys] = parent->values[child_index];
    child->num_keys++;
    
    if (!child->is_leaf) {
        child->children[child->num_keys] = right_sibling->children[0];
    }
    
    strcpy(parent->keys[child_index], right_sibling->keys[0]);
    parent->values[child_index] = right_sibling->values[0];
    
    for (int i = 1; i < right_sibling->num_keys; i++) {
        strcpy(right_sibling->keys[i - 1], right_sibling->keys[i]);
        right_sibling->values[i - 1] = right_sibling->values[i];
    }
    
    if (!right_sibling->is_leaf) {
        for (int i = 1; i <= right_sibling->num_keys; i++) {
            right_sibling->children[i - 1] = right_sibling->children[i];
        }
    }
    
    right_sibling->num_keys--;
}

void btree_delete_from_node(BTreeNode* node, const char* key) {
    int idx = 0;
    while (idx < node->num_keys && strcmp(key, node->keys[idx]) > 0) {
        idx++;
    }
    
    if (idx < node->num_keys && strcmp(key, node->keys[idx]) == 0) {
        if (node->is_leaf) {
            for (int i = idx; i < node->num_keys - 1; i++) {
                strcpy(node->keys[i], node->keys[i + 1]);
                node->values[i] = node->values[i + 1];
            }
            node->num_keys--;
        } else {
            BTreeNode* left_child = node->children[idx];
            BTreeNode* right_child = node->children[idx + 1];
            
            if (left_child->num_keys >= MIN_KEYS + 1) {
                char pred_key[KEY_MAX_LEN + 1];
                double pred_value;
                btree_get_predecessor(left_child, pred_key, &pred_value);
                strcpy(node->keys[idx], pred_key);
                node->values[idx] = pred_value;
                btree_delete_from_node(left_child, pred_key);
            } else if (right_child->num_keys >= MIN_KEYS + 1) {
                char succ_key[KEY_MAX_LEN + 1];
                double succ_value;
                btree_get_successor(right_child, succ_key, &succ_value);
                strcpy(node->keys[idx], succ_key);
                node->values[idx] = succ_value;
                btree_delete_from_node(right_child, succ_key);
            } else {
                btree_merge_children(node, idx);
                btree_delete_from_node(left_child, key);
            }
        }
    } else {
        if (node->is_leaf) {
            return; 
        }
        
        BTreeNode* child = node->children[idx];
        
        if (child->num_keys == MIN_KEYS) {
            if (idx > 0 && node->children[idx - 1]->num_keys >= MIN_KEYS + 1) {
                btree_borrow_from_left(node, idx);
            }
            else if (idx < node->num_keys && node->children[idx + 1]->num_keys >= MIN_KEYS + 1) {
                btree_borrow_from_right(node, idx);
            }

            else {
                if (idx < node->num_keys) {
                    btree_merge_children(node, idx);
                } else {
                    btree_merge_children(node, idx - 1);
                    child = node->children[idx - 1];
                }
            }
        }
        
        btree_delete_from_node(child, key);
    }
}

bool btree_delete(BTree* tree, const char* key) {
    if (tree->root == NULL || tree->root->num_keys == 0) {
        return false;
    }
    
    double dummy;
    if (!btree_search(tree->root, key, &dummy)) {
        return false;
    }
    
    btree_delete_from_node(tree->root, key);
    
    if (tree->root->num_keys == 0 && !tree->root->is_leaf) {
        BTreeNode* old_root = tree->root;
        tree->root = tree->root->children[0];
        free(old_root);
    }
    
    return true;
}

void btree_print_to_file(BTreeNode* node, int level, FILE* output) {
    if (node == NULL) return;
    
    for (int i = 0; i < level; i++) {
        fprintf(output, "  ");
    }
    
    fprintf(output, "[");
    for (int i = 0; i < node->num_keys; i++) {
        fprintf(output, "(%s, %.2f)", node->keys[i], node->values[i]);
        if (i < node->num_keys - 1) fprintf(output, ", ");
    }
    fprintf(output, "]\n");
    
    if (!node->is_leaf) {
        for (int i = 0; i <= node->num_keys; i++) {
            btree_print_to_file(node->children[i], level + 1, output);
        }
    }
}

void btree_destroy(BTreeNode* node) {
    if (node == NULL) return;
    
    if (!node->is_leaf) {
        for (int i = 0; i <= node->num_keys; i++) {
            btree_destroy(node->children[i]);
        }
    }
    free(node);
}