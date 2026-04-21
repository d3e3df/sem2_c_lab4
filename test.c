#include "btree.h"
#include <assert.h>
#include <stdio.h>
#include <stdbool.h>

// Вспомогательная функция: проверка высоты дерева 
bool check_leaf_height(BTreeNode* node, int current_height, int* leaf_height) {
    if (node == NULL) return true;
    
    if (node->is_leaf) {
        if (*leaf_height == -1) {
            *leaf_height = current_height;
            return true;
        }
        return current_height == *leaf_height;
    }
    
    for (int i = 0; i <= node->num_keys; i++) {
        if (!check_leaf_height(node->children[i], current_height + 1, leaf_height)) {
            return false;
        }
    }
    return true;
}

bool is_balanced(BTree* tree) {
    if (tree->root == NULL || tree->root->num_keys == 0) return true;
    int leaf_height = -1;
    return check_leaf_height(tree->root, 0, &leaf_height);
}

// ТЕСТ 1: Вставка и поиск 
void test_insert_and_search() {
    printf("Тест 1: Вставка и поиск... ");
    BTree* tree = btree_create();
    
    btree_insert(tree, "c", 5.5);
    btree_insert(tree, "d", 3.14);
    btree_insert(tree, "a", 2.7);
    
    double val;
    assert(btree_search(tree->root, "c", &val) && val == 5.5);
    assert(btree_search(tree->root, "d", &val) && val == 3.14);
    assert(btree_search(tree->root, "a", &val) && val == 2.7);
    assert(!btree_search(tree->root, "f", &val));
    
    btree_destroy(tree->root);
    free(tree);
    printf("OK\n");
}

// ТЕСТ 2: Пустое дерево 
void test_empty_tree() {
    printf("Тест 2: Поиск в пустом дереве... ");
    BTree* tree = btree_create();
    
    double val;
    assert(!btree_search(tree->root, "any", &val));
    assert(tree->root->num_keys == 0);
    
    btree_destroy(tree->root);
    free(tree);
    printf("OK\n");
}

// ТЕСТ 3: Запрет дубликатов 
void test_insert_duplicate() {
    printf("Тест 3: Запрет дубликатов... ");
    BTree* tree = btree_create();
    
    btree_insert(tree, "key", 1.0);
    btree_insert(tree, "key", 2.0);
    
    double val;
    btree_search(tree->root, "key", &val);
    assert(val == 1.0);
    
    btree_destroy(tree->root);
    free(tree);
    printf("OK\n");
}

// ТЕСТ 4: Разделение корня 
void test_split_root() {
    printf("Тест 4: Разделение корня... ");
    BTree* tree = btree_create();
    
    btree_insert(tree, "a", 1.0);
    btree_insert(tree, "b", 2.0);
    btree_insert(tree, "c", 3.0);
    btree_insert(tree, "d", 4.0);
    
    assert(tree->root->num_keys == 1);
    assert(is_balanced(tree));
    
    double val;
    assert(btree_search(tree->root, "a", &val));
    assert(btree_search(tree->root, "b", &val));
    assert(btree_search(tree->root, "c", &val));
    assert(btree_search(tree->root, "d", &val));
    
    btree_destroy(tree->root);
    free(tree);
    printf("OK\n");
}

// ТЕСТ 5: Удаление из листа 
void test_delete_from_leaf() {
    printf("Тест 5: Удаление из листа... ");
    BTree* tree = btree_create();
    
    btree_insert(tree, "x", 1.0);
    btree_insert(tree, "y", 2.0);
    btree_insert(tree, "z", 3.0);
    
    assert(btree_delete(tree, "y"));
    assert(!btree_delete(tree, "y"));
    assert(is_balanced(tree));
    
    double val;
    assert(btree_search(tree->root, "x", &val));
    assert(!btree_search(tree->root, "y", &val));
    assert(btree_search(tree->root, "z", &val));
    
    btree_destroy(tree->root);
    free(tree);
    printf("OK\n");
}

// ТЕСТ 6: Удаление из внутреннего узла 
void test_delete_from_internal() {
    printf("Тест 6: Удаление из внутреннего узла... ");
    BTree* tree = btree_create();
    
    btree_insert(tree, "m", 1.0);
    btree_insert(tree, "a", 2.0);
    btree_insert(tree, "z", 3.0);
    btree_insert(tree, "b", 4.0);
    btree_insert(tree, "y", 5.0);
    btree_insert(tree, "c", 6.0);
    
    assert(btree_delete(tree, "m"));
    assert(is_balanced(tree));
    
    double val;
    assert(!btree_search(tree->root, "m", &val));
    assert(btree_search(tree->root, "a", &val));
    assert(btree_search(tree->root, "z", &val));
    
    btree_destroy(tree->root);
    free(tree);
    printf("OK\n");
}

// ТЕСТ 7: Удаление с перераспределением 
void test_delete_with_redistribution() {
    printf("Тест 7: Удаление с перераспределением от брата... ");
    BTree* tree = btree_create();
    
    btree_insert(tree, "d", 1.0);
    btree_insert(tree, "b", 2.0);
    btree_insert(tree, "f", 3.0);
    btree_insert(tree, "a", 4.0);
    btree_insert(tree, "c", 5.0);
    btree_insert(tree, "e", 6.0);
    btree_insert(tree, "g", 7.0);
    
    assert(btree_delete(tree, "a"));
    assert(is_balanced(tree));
    
    double val;
    assert(btree_search(tree->root, "b", &val));
    assert(!btree_search(tree->root, "a", &val));
    
    btree_destroy(tree->root);
    free(tree);
    printf("OK\n");
}

// ТЕСТ 8: Удаление с слиянием 
void test_delete_with_merge() {
    printf("Тест 8: Удаление с слиянием узлов... ");
    BTree* tree = btree_create();
    
    btree_insert(tree, "d", 1.0);
    btree_insert(tree, "b", 2.0);
    btree_insert(tree, "f", 3.0);
    btree_insert(tree, "a", 4.0);
    btree_insert(tree, "c", 5.0);
    btree_insert(tree, "e", 6.0);
    
    assert(btree_delete(tree, "a"));
    assert(btree_delete(tree, "b"));
    assert(is_balanced(tree));
    
    double val;
    assert(btree_search(tree->root, "c", &val));
    
    btree_destroy(tree->root);
    free(tree);
    printf("OK\n");
}

// ТЕСТ 9: Удаление несуществующего
void test_delete_nonexistent() {
    printf("Тест 9: Удаление несуществующего... ");
    BTree* tree = btree_create();
    
    btree_insert(tree, "hello", 1.0);
    btree_insert(tree, "world", 2.0);
    
    assert(!btree_delete(tree, "missing"));
    assert(is_balanced(tree));
    
    btree_destroy(tree->root);
    free(tree);
    printf("OK\n");
}

// ТЕСТ 10: 20+ узлов 
void test_20_nodes() {
    printf("Тест 10: Работа с 20+ узлами... ");
    BTree* tree = btree_create();
    
    char keys[25][7] = {
        "a", "b", "c", "d", "e",
        "f", "g", "h", "i", "j",
        "ab", "ac", "ad", "ae", "af",
        "ba", "bb", "bc", "bd", "be",
        "ca", "cb", "cc", "cd", "ce"
    };
    
    double values[25] = {
        1.0, 2.0, 3.0, 4.0, 5.0,
        6.0, 7.0, 8.0, 9.0, 10.0,
        11.0, 12.0, 13.0, 14.0, 15.0,
        16.0, 17.0, 18.0, 19.0, 20.0,
        21.0, 22.0, 23.0, 24.0, 25.0
    };
    
    for (int i = 0; i < 25; i++) {
        btree_insert(tree, keys[i], values[i]);
    }
    
    assert(is_balanced(tree));
    
    double val;
    for (int i = 0; i < 25; i++) {
        assert(btree_search(tree->root, keys[i], &val));
        assert(val == values[i]);
    }
    
    assert(btree_delete(tree, "c"));
    assert(btree_delete(tree, "ab"));
    assert(is_balanced(tree));
    assert(!btree_search(tree->root, "c", &val));
    assert(!btree_search(tree->root, "ab", &val));
    
    btree_destroy(tree->root);
    free(tree);
    printf("OK\n");
}

int main() {
    printf("\nUNIT-TESTS: B-ДЕРЕВО ПОРЯДКА 2\n\n");
    
    test_insert_and_search();
    test_empty_tree();
    test_insert_duplicate();
    test_split_root();
    test_delete_from_leaf();
    test_delete_from_internal();
    test_delete_with_redistribution();
    test_delete_with_merge();
    test_delete_nonexistent();
    test_20_nodes();
    
    printf("\nВСЕ 10 ТЕСТОВ ПРОЙДЕНЫ!\n");
    return 0;
}