#include "avl.h"
#include <inttypes.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    struct node *root = NULL;
    char cmd[32];

    while (scanf("%31s", cmd) == 1) {
        if (strcmp(cmd, "INSERT") == 0) {
            int32_t x;
            if (scanf("%" SCNd32, &x) == 1) {
                root = avl_insert(root, x);
            }
        } else if (strcmp(cmd, "DELETE") == 0) {
            int32_t x;
            if (scanf("%" SCNd32, &x) == 1) {
                root = avl_delete(root, x);
            }
        } else if (strcmp(cmd, "EXISTS") == 0) {
            int32_t x;
            if (scanf("%" SCNd32, &x) == 1) {
                printf("%s\n", bst_exists(root, x) ? "true" : "false");
            }
        } else if (strcmp(cmd, "NEXT") == 0) {
            int32_t x;
            if (scanf("%" SCNd32, &x) == 1) {
                struct node const *res = bst_next(root, x);
                if (res != NULL) {
                    printf("%" PRId32 "\n", res->key);
                } else {
                    printf("none\n");
                }
            }
        } else if (strcmp(cmd, "PREV") == 0) {
            int32_t x;
            if (scanf("%" SCNd32, &x) == 1) {
                struct node const *res = bst_prev(root, x);
                if (res != NULL) {
                    printf("%" PRId32 "\n", res->key);
                } else {
                    printf("none\n");
                }
            }
        } else if (strcmp(cmd, "KTH") == 0) {
            int64_t k;
            if (scanf("%" SCNd64, &k) == 1) {
                struct node const *res = bst_kth(root, k);
                if (res != NULL) {
                    printf("%" PRId32 "\n", res->key);
                } else {
                    printf("none\n");
                }
            }
        } else if (strcmp(cmd, "RANK") == 0) {
            int32_t x;
            if (scanf("%" SCNd32, &x) == 1) {
                printf("%zu\n", bst_rank(root, x));
            }
        } else if (strcmp(cmd, "RANGE_COUNT") == 0) {
            int32_t l, r;
            if (scanf("%" SCNd32 " %" SCNd32, &l, &r) == 2) {
                printf("%zu\n", range_count(root, l, r));
            }
        } else if (strcmp(cmd, "RANGE_SUM") == 0) {
            int32_t l, r;
            if (scanf("%" SCNd32 " %" SCNd32, &l, &r) == 2) {
                printf("%" PRId64 "\n", range_sum(root, l, r));
            }
        }
    }

    tree_clear(root);
    return 0;
}




/*
true
false
15
5
5
15
2
3
20
3
none
*/