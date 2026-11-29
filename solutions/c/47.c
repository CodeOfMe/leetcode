// 47. Permutations II
#include "common.h"

// Python 版用集合去重生成全部不重复排列。这里先排序，再在回溯时对同一层重复值剪枝。
static int cmp_int(const void* a, const void* b) { return (*(int*)a) - (*(int*)b); }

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
        // 跳过同一层重复值与前一个未被使用的相同值
        if (used[i]) continue;
        if (i > 0 && nums[i] == nums[i - 1] && !used[i - 1]) continue;
        used[i] = 1;
        path[depth] = nums[i];
        backtrack(nums, n, used, path, depth + 1, out, cnt);
        used[i] = 0;
    }
}

int** permuteUnique(int* nums, int numsSize, int* returnSize, int** returnColumnSizes) {
    qsort(nums, numsSize, sizeof(int), cmp_int); // 先排序，便于剪枝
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
