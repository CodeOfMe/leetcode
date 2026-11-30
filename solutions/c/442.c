// 442. Find All Duplicates in an Array
#include "common.h"

// 寻找数组中重复的元素：利用原地取反标记。
// 对每个 nums[i]，看 abs(nums[i])-1 位置：若该位置数值 < 0 表示之前已访问过，加入结果；
// 否则把该位置取反，标记为已访问。
int* findDuplicates(int* nums, int numsSize, int* returnSize) {
    int* out = (int*)malloc(sizeof(int) * (numsSize > 0 ? numsSize : 1));
    int outN = 0;
    for (int i = 0; i < numsSize; i++) {
        int v = abs(nums[i]);
        if (nums[v - 1] < 0) {
            out[outN++] = v;  // 之前已访问过，加入结果
        } else {
            nums[v - 1] *= -1;  // 取反标记为已访问
        }
    }
    *returnSize = outN;
    return out;
}
