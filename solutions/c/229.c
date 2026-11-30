// 229. Majority Element II
#include "common.h"

// 摩尔投票法找出现次数超过 n/3 的元素（最多两个候选），再用 count 验证
int* majorityElement(int* nums, int numsSize, int* returnSize) {
    int c1 = 0, c2 = 1, cnt1 = 0, cnt2 = 0;
    for (int i = 0; i < numsSize; i++) {
        if (nums[i] == c1) cnt1++;
        else if (nums[i] == c2) cnt2++;
        else if (cnt1 == 0) { c1 = nums[i]; cnt1 = 1; }
        else if (cnt2 == 0) { c2 = nums[i]; cnt2 = 1; }
        else { cnt1--; cnt2--; }
    }
    int* res = (int*)malloc(sizeof(int) * 2);
    *returnSize = 0;
    int n1 = 0, n2 = 0;
    for (int i = 0; i < numsSize; i++) {
        if (nums[i] == c1) n1++;
        if (nums[i] == c2) n2++;
    }
    if (n1 > numsSize / 3) res[(*returnSize)++] = c1;
    if (n2 > numsSize / 3) res[(*returnSize)++] = c2;
    return res;
}
