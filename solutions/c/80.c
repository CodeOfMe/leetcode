// 80. Remove Duplicates from Sorted Array II
#include "common.h"

// 允许每个值最多重复两次：i 是写指针，j 是读指针。
// 当 nums[i-2] != nums[j] 时把 nums[j] 写到 i，保证任意值最多留两个。
int removeDuplicates(int* nums, int numsSize) {
    int i = 2;
    for (int j = 2; j < numsSize; j++) {
        if (nums[i - 2] != nums[j]) {
            nums[i] = nums[j];
            i++;
        }
    }
    return i < numsSize ? i : numsSize;   // min(i, len)
}
