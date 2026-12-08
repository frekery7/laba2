#ifndef AVL_H
#define AVL_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

struct node {
    int32_t key;        /* Значение */
    int height;         /* Высота, для NULL = 0 */
    size_t size;        /* Количество узлов в поддереве */
    int64_t sum;        /* Префиксная сумма */
    struct node *left;  /* Левый потомок */
    struct node *right; /* Правый потомок */
};


struct node *avl_insert(struct node *root, int32_t key);
struct node *avl_delete(struct node *root, int32_t key);
void tree_clear(struct node *root);

bool bst_exists(struct node const *root, int32_t key);
struct node const *bst_next(struct node const *root, int32_t key);
struct node const *bst_prev(struct node const *root, int32_t key);
struct node const *bst_kth(struct node const *root, int64_t k);
size_t bst_rank(struct node const *root, int32_t key);
size_t range_count(struct node const *root, int32_t left, int32_t right);
int64_t range_sum(struct node const *root, int32_t left, int32_t right);

#endif
