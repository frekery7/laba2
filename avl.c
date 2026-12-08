#include "avl.h"
#include <stdlib.h>

static int get_height(struct node const *n) {
    return (n != NULL) ? n->height : 0;
}

static size_t get_size(struct node const *n) {
    return (n != NULL) ? n->size : 0;
}

static int64_t get_sum(struct node const *n) {
    return (n != NULL) ? n->sum : 0;
}

static void update_node(struct node *n) {
    if (n == NULL) {
        return;
    }
    int lh = get_height(n->left);
    int rh = get_height(n->right);
    n->height = ((lh > rh) ? lh : rh) + 1;
    n->size = get_size(n->left) + get_size(n->right) + 1;
    n->sum = get_sum(n->left) + get_sum(n->right) + n->key;
}

static int balance_factor(struct node const *n) {
    return (n != NULL) ? (get_height(n->right) - get_height(n->left)) : 0;
}

static struct node *rotate_right(struct node *y) {
    struct node *x = y->left;
    struct node *t2 = x->right;

    x->right = y;
    y->left = t2;

    update_node(y);
    update_node(x);
    return x;
}

static struct node *rotate_left(struct node *x) {
    struct node *y = x->right;
    struct node *t2 = y->left;

    y->left = x;
    x->right = t2;

    update_node(x);
    update_node(y);
    return y;
}

static struct node *rebalance(struct node *root) {
    if (root == NULL) {
        return NULL;
    }

    update_node(root);
    int bf = balance_factor(root);

    if (bf == 2) {
        if (balance_factor(root->right) < 0) {
            root->right = rotate_right(root->right);
        }
        return rotate_left(root);
    }

    if (bf == -2) {
        if (balance_factor(root->left) > 0) {
            root->left = rotate_left(root->left);
        }
        return rotate_right(root);
    }

    return root;
}

struct node *avl_insert(struct node *root, int32_t key) {
    if (root == NULL) {
        struct node *n = malloc(sizeof(*n));
        if (n == NULL) {
            return NULL;
        }
        n->key = key;
        n->height = 1;
        n->size = 1;
        n->sum = key;
        n->left = NULL;
        n->right = NULL;
        return n;
    }

    if (key < root->key) {
        root->left = avl_insert(root->left, key);
    } else if (key > root->key) {
        root->right = avl_insert(root->right, key);
    } else {
        return root;
    }

    return rebalance(root);
}

static struct node *find_min(struct node *root) {
    while (root->left != NULL) {
        root = root->left;
    }
    return root;
}

struct node *avl_delete(struct node *root, int32_t key) {
    if (root == NULL) {
        return NULL;
    }

    if (key < root->key) {
        root->left = avl_delete(root->left, key);
    } else if (key > root->key) {
        root->right = avl_delete(root->right, key);
    } else {
        if (root->left == NULL || root->right == NULL) {
            struct node *child = (root->left != NULL) ? root->left : root->right;
            free(root);
            return child;
        }
        struct node *succ = find_min(root->right);
        root->key = succ->key;
        root->right = avl_delete(root->right, succ->key);
    }

    return rebalance(root);
}

bool bst_exists(struct node const *root, int32_t key) {
    struct node const *curr = root;
    while (curr != NULL) {
        if (key < curr->key) {
            curr = curr->left;
        } else if (key > curr->key) {
            curr = curr->right;
        } else {
            return true;
        }
    }
    return false;
}

struct node const *bst_next(struct node const *root, int32_t key) {
    struct node const *ans = NULL;
    struct node const *curr = root;
    while (curr != NULL) {
        if (curr->key > key) {
            ans = curr;
            curr = curr->left;
        } else {
            curr = curr->right;
        }
    }
    return ans;
}

struct node const *bst_prev(struct node const *root, int32_t key) {
    struct node const *ans = NULL;
    struct node const *curr = root;
    while (curr != NULL) {
        if (curr->key < key) {
            ans = curr;
            curr = curr->right;
        } else {
            curr = curr->left;
        }
    }
    return ans;
}

struct node const *bst_kth(struct node const *root, int64_t k) {
    if (root == NULL || k < 0 || (uint64_t)k >= root->size) {
        return NULL;
    }
    size_t idx = (size_t)k;
    struct node const *curr = root;
    while (curr != NULL) {
        size_t left_s = get_size(curr->left);
        if (idx < left_s) {
            curr = curr->left;
        } else if (idx == left_s) {
            return curr;
        } else {
            idx -= left_s + 1;
            curr = curr->right;
        }
    }
    return NULL;
}

size_t bst_rank(struct node const *root, int32_t key) {
    size_t res = 0;
    struct node const *curr = root;
    while (curr != NULL) {
        if (key > curr->key) {
            res += get_size(curr->left) + 1;
            curr = curr->right;
        } else {
            curr = curr->left;
        }
    }
    return res;
}

static size_t count_less_or_equal(struct node const *root, int32_t key) {
    size_t res = 0;
    struct node const *curr = root;
    while (curr != NULL) {
        if (key >= curr->key) {
            res += get_size(curr->left) + 1;
            curr = curr->right;
        } else {
            curr = curr->left;
        }
    }
    return res;
}

size_t range_count(struct node const *root, int32_t left, int32_t right) {
    if (root == NULL || left > right) {
        return 0;
    }
    return count_less_or_equal(root, right) - bst_rank(root, left);
}

static int64_t sum_less(struct node const *root, int32_t key) {
    int64_t res = 0;
    struct node const *curr = root;
    while (curr != NULL) {
        if (key > curr->key) {
            res += get_sum(curr->left) + curr->key;
            curr = curr->right;
        } else {
            curr = curr->left;
        }
    }
    return res;
}

static int64_t sum_less_or_equal(struct node const *root, int32_t key) {
    int64_t res = 0;
    struct node const *curr = root;
    while (curr != NULL) {
        if (key >= curr->key) {
            res += get_sum(curr->left) + curr->key;
            curr = curr->right;
        } else {
            curr = curr->left;
        }
    }
    return res;
}

int64_t range_sum(struct node const *root, int32_t left, int32_t right) {
    if (root == NULL || left > right) {
        return 0;
    }
    return sum_less_or_equal(root, right) - sum_less(root, left);
}

void tree_clear(struct node *root) {
    if (root == NULL) {
        return;
    }
    tree_clear(root->left);
    tree_clear(root->right);
    free(root);
}
