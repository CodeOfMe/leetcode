// 77. Combinations
#include "common.h"

// 忠实还原 Python 的 BFS 式逐数字扩展：维护当前组合集合，
// 每加入一个数字 num，就把 num 追加到所有长度 < k 的已有组合后面。
// 用动态数组保存所有组合（每条是一个 int*）。
struct Combos {
    int** data;
    int* colSizes;
    int size, cap;
};

static void combos_push(struct Combos* c, const int* arr, int len) {
    int* p = (int*)malloc(sizeof(int) * (len > 0 ? len : 1));
    for (int i = 0; i < len; i++) p[i] = arr[i];
    if (c->size == c->cap) {
        c->cap = c->cap ? c->cap * 2 : 8;
        c->data = (int**)realloc(c->data, sizeof(int*) * c->cap);
        c->colSizes = (int*)realloc(c->colSizes, sizeof(int) * c->cap);
    }
    c->data[c->size] = p;
    c->colSizes[c->size] = len;
    c->size++;
}

int** combine(int n, int k, int* returnSize, int** returnColumnSizes) {
    struct Combos cur = {NULL, NULL, 0, 0};
    combos_push(&cur, NULL, 0);   // 初始一个空组合 []
    for (int num = 1; num <= n; num++) {
        // 把 num 追加到所有长度 < k 的已有组合后面，得到新增组合
        int base = cur.size;
        for (int i = 0; i < base; i++) {
            if (cur.colSizes[i] < k) {
                int* arr = (int*)malloc(sizeof(int) * (cur.colSizes[i] + 1));
                for (int j = 0; j < cur.colSizes[i]; j++) arr[j] = cur.data[i][j];
                arr[cur.colSizes[i]] = num;
                combos_push(&cur, arr, cur.colSizes[i] + 1);
                free(arr);
            }
        }
    }
    // 收集所有长度恰为 k 的完整组合
    int** res = (int**)malloc(sizeof(int*) * (cur.size > 0 ? cur.size : 1));
    int* colSizes = (int*)malloc(sizeof(int) * (cur.size > 0 ? cur.size : 1));
    int cnt = 0;
    for (int i = 0; i < cur.size; i++) {
        if (cur.colSizes[i] == k) {
            res[cnt] = cur.data[i];
            colSizes[cnt] = cur.colSizes[i];
            cnt++;
        } else {
            free(cur.data[i]);
        }
    }
    free(cur.data);
    free(cur.colSizes);
    *returnSize = cnt;
    *returnColumnSizes = colSizes;
    return res;
}
