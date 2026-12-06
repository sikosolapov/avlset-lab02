#include "avlset.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>

int main(void) {
    AvlSet *set = avlset_create();

    if (!set) {
        fputs("avlset_create failed\n", stderr);
        return EXIT_FAILURE;
    }
    char cmd[32];

    int status = EXIT_SUCCESS;
    while (scanf("%31s", cmd) == 1) {
        // Условие гарантирует корректный ввод, поэтому проверки будут пропущены
        if (strcmp(cmd, "INSERT") == 0) {
            int32_t key;
            scanf("%" SCNd32, &key);
            avlset_insert(set, key);
        } else if (strcmp(cmd, "DELETE") == 0) {
            int32_t key;
            scanf("%" SCNd32, &key);
            avlset_delete(set, key);
        } else if (strcmp(cmd, "EXISTS") == 0) {
            int32_t key;
            scanf("%" SCNd32, &key);
            puts(avlset_exists(set, key) ? "true" : "false");
        } else if (strcmp(cmd, "NEXT") == 0) {
            int32_t key, res;
            scanf("%" SCNd32, &key);
            if (avlset_next(set, key, &res)){
                printf("%" PRId32 "\n", res);
            } else {
                puts("none");
            }
        } else if (strcmp(cmd, "PREV") == 0){
            int32_t key, res;
            scanf("%" SCNd32, &key);
            if (avlset_prev(set, key, &res)){
                printf("%" PRId32 "\n", res);
            } else {
                puts("none");
            }
        } else if (strcmp(cmd, "RANK")==0){
            int32_t key;
            scanf("%" SCNd32, &key);
            printf("%" PRIu32 "\n", avlset_rank(set, key));          
        } else if (strcmp(cmd, "KTH")==0){
            uint32_t k;
            int32_t res;
            scanf("%" SCNu32, &k);
            if (avlset_kth(set, k, &res)){
                printf("%" PRId32 "\n", res);
            } else {
                puts("none");
            }
        } else if (strcmp(cmd, "RANGE_COUNT")==0){
            int32_t left, right;
            scanf("%" SCNd32 "%" SCNd32, &left, &right);
            printf("%" PRIu32 "\n", avlset_range_count(set, left, right));
        } else if (strcmp(cmd, "RANGE_SUM")==0){
            int32_t left, right;
            scanf("%" SCNd32 "%" SCNd32, &left, &right);
            printf("%" PRId64 "\n", avlset_range_sum(set, left, right));
        } else if (strcmp(cmd, "DELETE_RANGE")==0){
            int32_t left, right;
            scanf("%" SCNd32 "%" SCNd32, &left, &right);
            avlset_delete_range(set, left, right);
        }
    }
    avlset_destroy(set);
    return status;
}
