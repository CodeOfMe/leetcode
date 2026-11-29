// 724. Find Pivot Index
#include "common.h"

int pivotIndex(int* nums, int numsSize) {
    // 计算整个数组元素之和
    int sm = 0;
    for (int i = 0; i < numsSize; i++) sm += nums[i];

    int cur = 0;  // 当前累积和

    for (int i = 0; i < numsSize; i++) {
        // 如果当前累积和等于剩余部分的总和，返回索引 i
        if (cur == sm - cur - nums[i]) return i;
        // 更新当前累积和
        cur += nums[i];
    }
    // 如果没有找到平衡索引，则返回 -1
    return -1;
}
