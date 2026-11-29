// 283. Move Zeroes
#include "common.h"

// 把所有 0 移到数组末尾，非零元素保持原有相对顺序（与原 Python 结果等价）
void moveZeroes(int* nums, int numsSize) {
    int write = 0;
    for (int i = 0; i < numsSize; i++)
        if (nums[i] != 0) nums[write++] = nums[i];
    while (write < numsSize) nums[write++] = 0;
}
