// 90. Subsets II
#include "common.h"

static int cmpInt(const void* a, const void* b) {
    return (*(int*)a) - (*(int*)b);
}

// 返回所有不重复子集：排序后回溯，同层跳过重复值实现去重
void backtrack(int* nums, int n, int start, int* path, int pathLen,
               int*** out, int* outSizes, int* outLen, int* colSizes) {
    // 记录当前路径为一个子集
    int* copy = (int*)malloc(sizeof(int) * (pathLen + 1));
    for (int i = 0; i < pathLen; i++) copy[i] = path[i];
    colSizes[*outLen] = pathLen;
    (*out)[*outLen] = copy;
    outSizes[*outLen] = pathLen;
    (*outLen)++;

    for (int i = start; i < n; i++) {
        if (i > start && nums[i] == nums[i - 1]) continue; // 同层去重
        path[pathLen] = nums[i];
        backtrack(nums, n, i + 1, path, pathLen + 1, out, outSizes, outLen, colSizes);
    }
}

int** subsetsWithDup(int* nums, int numsSize, int* returnSize, int** returnColumnSizes) {
    qsort(nums, numsSize, sizeof(int), cmpInt);

    int max = 1 << numsSize;
    int** out = (int**)malloc(sizeof(int*) * max);
    int* colSizes = (int*)malloc(sizeof(int) * max);
    int outLen = 0;

    int* path = (int*)malloc(sizeof(int) * (numsSize + 1));
    backtrack(nums, numsSize, 0, path, 0, &out, colSizes, &outLen, colSizes);
    free(path);

    *returnSize = outLen;
    *returnColumnSizes = colSizes;
    return out;
}
