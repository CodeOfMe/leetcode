// 40. Combination Sum II
#include "common.h"

// 忠实还原 Python 的 dfs：每次从候选列表里移除选中的元素再递归，
// 用 path 去重保证组合唯一，i>1 且相邻相等时跳过。

// 判断 path 是否已存在于 res 中
static bool path_in_res(int** res, int resSize, int* colSizes, int* path, int len) {
    for (int r = 0; r < resSize; r++) {
        if (colSizes[r] != len) continue;
        bool same = true;
        for (int k = 0; k < len; k++) if (res[r][k] != path[k]) { same = false; break; }
        if (same) return true;
    }
    return false;
}

static void dfs(int* nums, int n, int target, int index,
                int* path, int plen,
                int*** res, int* resSize, int* resCap, int** colSizes) {
    if (target < 0) return;
    if (target == 0) {
        if (!path_in_res(*res, *resSize, *colSizes, path, plen)) {
            if (*resSize == *resCap) {
                *resCap *= 2;
                *res = (int**)realloc(*res, sizeof(int*) * (*resCap));
                *colSizes = (int*)realloc(*colSizes, sizeof(int) * (*resCap));
            }
            int* copy = (int*)malloc(sizeof(int) * plen);
            for (int k = 0; k < plen; k++) copy[k] = path[k];
            (*res)[*resSize] = copy;
            (*colSizes)[*resSize] = plen;
            (*resSize)++;
        }
        return;
    }

    for (int i = index; i < n; i++) {
        if (i > 1 && nums[i] == nums[i - 1]) continue;

        // 构造 nums[:i] + nums[i+1:]（移除下标 i 的元素）
        int* sub = (int*)malloc(sizeof(int) * (n - 1));
        int p = 0;
        for (int k = 0; k < n; k++) if (k != i) sub[p++] = nums[k];

        int* npath = (int*)malloc(sizeof(int) * (plen + 1));
        for (int k = 0; k < plen; k++) npath[k] = path[k];
        npath[plen] = nums[i];

        dfs(sub, n - 1, target - nums[i], i, npath, plen + 1, res, resSize, resCap, colSizes);

        free(sub);
        free(npath);
    }
}

static int cmp_int(const void* a, const void* b) {
    int x = *(const int*)a, y = *(const int*)b;
    return (x > y) - (x < y);
}

int** combinationSum2(int* candidates, int candidatesSize, int target,
                      int* returnSize, int** returnColumnSizes) {
    int* sorted = (int*)malloc(sizeof(int) * candidatesSize);
    memcpy(sorted, candidates, sizeof(int) * candidatesSize);
    qsort(sorted, candidatesSize, sizeof(int), cmp_int);

    int cap = 64, sz = 0;
    int** res = (int**)malloc(sizeof(int*) * cap);
    int* colSizes = (int*)malloc(sizeof(int) * cap);

    dfs(sorted, candidatesSize, target, 0, NULL, 0, &res, &sz, &cap, &colSizes);

    free(sorted);
    *returnSize = sz;
    *returnColumnSizes = colSizes;
    return res;
}
