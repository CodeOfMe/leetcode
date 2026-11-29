// 46. Permutations
#include "common.h"

// Python 版直接用 itertools.permutations。这里用标准回溯法生成全部排列。
static void backtrack(int* nums, int n, int* used, int* path, int depth,
                      int*** out, int* cnt) {
    if (depth == n) {
        int* row = (int*)malloc(sizeof(int) * n);
        for (int i = 0; i < n; i++) row[i] = path[i];
        *out = (int*)realloc(*out, sizeof(int*) * (*cnt + 1));
        (*out)[*cnt] = row;
        (*cnt)++;
        return;
    }
    for (int i = 0; i < n; i++) {
        if (!used[i]) {
            used[i] = 1;
            path[depth] = nums[i];
            backtrack(nums, n, used, path, depth + 1, out, cnt);
            used[i] = 0;
        }
    }
}

int** permute(int* nums, int numsSize, int* returnSize, int** returnColumnSizes) {
    int** out = NULL;
    int cnt = 0;
    int* used = (int*)calloc(numsSize > 0 ? numsSize : 1, sizeof(int));
    int* path = (int*)malloc(sizeof(int) * (numsSize > 0 ? numsSize : 1));
    backtrack(nums, numsSize, used, path, 0, &out, &cnt);
    free(used); free(path);
    *returnSize = cnt;
    *returnColumnSizes = (int*)malloc(sizeof(int) * cnt);
    for (int i = 0; i < cnt; i++) (*returnColumnSizes)[i] = numsSize;
    return out;
}
