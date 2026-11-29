// 698. Partition to K Equal Sum Subsets
#include "common.h"

// 深度优先搜索：把每个数字尝试放入 k 个子集之一，配合回溯与降序排序剪枝
static int* gNums;
static int gN, gK, gTarget;

static bool dfs(int i, int* sums) {
    if (i == gN) return true;  // 所有数字都分配完毕
    for (int j = 0; j < gK; j++) {
        if (sums[j] + gNums[i] <= gTarget) {  // 加入后不超过目标和
            sums[j] += gNums[i];
            if (dfs(i + 1, sums)) return true;
            sums[j] -= gNums[i];  // 回溯
        }
    }
    return false;
}

static int cmpDesc(const void* a, const void* b) {
    return (*(int*)b) - (*(int*)a);
}

bool canPartitionKSubsets(int* nums, int numsSize, int k) {
    // 降序排序便于剪枝
    qsort(nums, numsSize, sizeof(int), cmpDesc);
    int sm = 0;
    for (int i = 0; i < numsSize; i++) sm += nums[i];
    if (sm % k != 0) return false;
    gNums = nums; gN = numsSize; gK = k; gTarget = sm / k;
    int* sums = (int*)calloc(k, sizeof(int));
    bool ans = dfs(0, sums);
    free(sums);
    return ans;
}
