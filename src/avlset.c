#include "avlset.h"
#include <stdlib.h>

struct node {
    int32_t key;
    int height;
    size_t size;
    int64_t sum;

    struct node *left;
    struct node *right;
};
struct AvlSet {
    struct node *root;
};

AvlSet *avlset_create(void) {
    return calloc(1, sizeof(AvlSet));
}
/*
* Вспомогательные функции для работы с деревом, которые были написаны в рамках ДЗ и на семинарах.
*/
// Из ДЗ код для получения размера, высоты дерева и суммы ключей в дереве
static size_t tree_size(const struct node *root) {
    return root ? root-> size : 0 ;
}
static int tree_height(const struct node *root) {
    return root ? root-> height : 0 ;
}
static int64_t tree_sum(const struct node *root) {
    return root ? root-> sum : 0 ;
}
// Из ДЗ код для обновления высоты, размера и суммы ключей в узле
static void update_node(struct node *node){
    int left_height = tree_height(node->left);
    int right_height = tree_height(node->right);
    node->height = (left_height > right_height ? left_height : right_height) + 1;
    node->size = tree_size(node->left) + tree_size(node->right) + 1;
    node->sum = tree_sum(node->left) + tree_sum(node->right) + node->key;
}
// Из ДЗ код для вычисления баланса узла
static int balance(const struct node *n){
    return n ? tree_height(n->left) - tree_height(n->right) : 0;
}
// Из ДЗ код для поворотов дерева
static struct node *rotate_left(struct node *x){
    struct node *y = x->right;
    x->right = y->left;
    y->left = x;
    update_node(x);
    update_node(y);
    return y;
}
static struct node *rotate_right(struct node *z){
    struct node *w = z->left;
    z->left = w->right;
    w->right = z;
    update_node(z);
    update_node(w);
    return w;
}
// Из ДЗ код для балансировки дерева
static struct node *rebalance(struct node *root){
    if (root == NULL) return NULL;
    update_node(root);
    int b = balance(root);
    if (b > 1){
        if (balance(root->left) < 0){
            root->left = rotate_left(root->left);
        }
        return rotate_right(root);
    }
    if (b < -1){
        if (balance(root->right) > 0){
            root->right = rotate_right(root->right);
        }
        return rotate_left(root);
    }
    return root;
}
// Из ДЗ код для вставки ключа в дерево
static struct node *avl_insert(struct node *root, int32_t key){
    if (root == NULL){
        struct node *n = malloc(sizeof *n);
        if (n == NULL) return NULL;
        n->key = key;
        n->height = 1;
        n->size = 1;
        n->sum = key;
        n->left = NULL;
        n->right = NULL;
        return n;
    }
    if (key < root->key){
        root->left = avl_insert(root->left, key);
    } else if (key > root->key){
        root->right = avl_insert(root->right, key);
    } else { 
        return root;
    }
    return rebalance(root);
}
// Из код для удаления ключа из дерева
static struct node *avl_delete(struct node *root, int32_t key){
    if (root == NULL) return NULL;
    if (key < root->key){
        root->left = avl_delete(root->left, key);
    } else if (key > root->key){
        root->right = avl_delete(root->right, key);
    } else { 
        if (root->left == NULL || root->right == NULL){
            struct node *child = root->left ? root->left : root->right;
            free(root);
            return child;
        }
        struct node *n = root->right;
        while (n->left != NULL){
            n = n->left;
        }
        root->key = n->key;
        root->right = avl_delete(root->right, n->key);
    }
    return rebalance(root);
}
// Из ДЗ код для очистки дерева без рекурсии, чтобы не было переполнения стека
static void tree_clear(struct node *root){
    while(root != NULL){
        if (root->left != NULL){
            struct node *ll = root->left;
            root->left = ll->right;
            ll->right = root;
            root = ll;
        } else {
            struct node *rr = root->right;
            free(root);
            root = rr;
        }
    }
}
// Из ДЗ код для поиска следующего и предыдущего ключа в дереве
static struct node const *bst_next(struct node const *root, int32_t key){
    struct node const *res = NULL;
    while( root != NULL){
        if (root->key > key){
            res = root;
            root = root->left;
        } else{
            root = root->right;
        }
    }
    return res;
}
static struct node const *bst_prev(struct node const *root, int32_t key){
    struct node const *res = NULL;
    while( root != NULL){
        if (root->key < key){
            res = root;
            root = root->right;
        } else{
            root = root->left;
        }
    }
    return res;
}
// из ДЗ код для поиска элемента с индексом k в отсортированном множестве
static struct node const *kth(struct node const *root, size_t k){
    while (root != NULL){
        size_t C = root->left ? root->left->size : 0;
        if (k < C){
            root = root->left;
        }   else if (k == C){
            return root;
        } else {
            k -= C + 1;
            root = root->right;
        }
    }
    return NULL;
}
// из  ДЗ для поиска количества элементов, строго меньших x
static size_t rank(struct node const *root, int32_t key){
    size_t res = 0;
    while (root != NULL){
        if (root->key < key){
            res += (root->left ? root->left->size : 0) + 1;
            root = root->right;
        } else {
            root = root->left;
        }
    }
    return res;
}
// из ДЗ код для поиска количества элементов в диапазоне [left, right]
// X - флаг, чтобы было удобненько читать
static size_t count_K2 (struct node const *root, int32_t key, int X){ // В честь горы К2
    size_t res = 0;
    while (root != NULL){
        if (root->key < key || (X && root->key == key)){
            res += (root->left ? root->left->size : 0) + 1;
            root = root->right;
        } else {
            root = root->left;
        }
    }
    return res;
}
static size_t range_count(
    struct node const *root,
    int32_t left,
    int32_t right
){
    if (left > right) return 0;
    return count_K2(root, right, 1) - count_K2(root, left, 0);
}
// адаптация count_K2 для подсчета суммы ключей в диапазоне [left, right]
static int64_t sum_K2 (struct node const *root, int32_t key, int X){ 
    int64_t res = 0;
    while(root != NULL){
        if (root->key < key || (X && root->key == key)){
            res += tree_sum(root->left) + root->key;
            root = root->right;
        } else {
            root = root->left;
        }
    }
    return res;
}
/*
* Конец вспомогательных функций для работы с деревом, которые были написаны в рамках ДЗ и на семинарах.
*/

void avlset_clear(AvlSet *set) {
    if (!set)
        return;
    tree_clear(set->root);
    set->root = NULL;
}

void avlset_destroy(AvlSet *set) {
    if (!set)
        return;
    avlset_clear(set);
    free(set);
}

void avlset_insert(AvlSet *set, int32_t key) {
    if (!set)
        return;
    set->root = avl_insert(set->root, key);
}

void avlset_delete(AvlSet *set, int32_t key) {
    if (!set)
        return;
    set->root = avl_delete(set->root, key);
}

bool avlset_exists(const AvlSet *set, int32_t key) {
    const struct node *root = set->root;
    while (root != NULL) {
        if (key == root->key)
            return true;
        root = key < root->key ? root->left : root->right;
    }
    return false;
}

bool avlset_next(const AvlSet *set, int32_t key, int32_t *result) {
    const struct node *next_node = bst_next(set->root, key);
    if (!next_node) return false;
    *result = next_node->key;
    return true; 
}

bool avlset_prev(const AvlSet *set, int32_t key, int32_t *result) {
    const struct node *prev_node = bst_prev(set->root, key);
    if (!prev_node) return false;
    *result = prev_node->key;
    return true; 
}

bool avlset_kth(const AvlSet *set, uint32_t k, int32_t *result) {
    const struct node *kth_node = kth(set->root, k);
    if (!kth_node) return false;
    *result = kth_node->key;
    return true; 
}

uint32_t avlset_rank(const AvlSet *set, int32_t key) {
    return (uint32_t)rank(set->root, key);
}

uint32_t avlset_range_count(const AvlSet *set, int32_t left, int32_t right) {
    return (uint32_t)range_count(set->root, left, right);
}

int64_t avlset_range_sum(const AvlSet *set, int32_t left, int32_t right) {
    if (left > right) return 0;
    return sum_K2(set->root, right, 1) - sum_K2(set->root, left, 0);
}

void avlset_delete_range(AvlSet *set, int32_t left, int32_t right) {
    (void)set;
    (void)left;
    (void)right; /* TODO */
}
