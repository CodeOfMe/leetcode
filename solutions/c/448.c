// 448. Find All Numbers Disappeared in an Array
#include "common.h"

// 标记出现过的数，按升序收集 1..n 中缺失的（与 Python 集合差等价）
int* findDisappearedNumbers(int* nums, int numsSize, int* returnSize) {
    bool* seen = (bool*)calloc(numsSize + 1, 1);
    for (int i = 0; i < numsSize; i++) seen[nums[i]] = true;
    int* res = (int*)malloc(sizeof(int) * (numsSize > 0 ? numsSize : 1));
    int k = 0;
    for (int x = 1; x <= numsSize; x++) if (!seen[x]) res[k++] = x;
    free(seen);
    *returnSize = k;
    return res;
}
