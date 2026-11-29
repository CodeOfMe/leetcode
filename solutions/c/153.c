// 153. Find Minimum in Rotated Sorted Array
#include "common.h"

// 中文: 返回最小值的方法是直接遍历取最小值（对应 Python 里直接用内置 min 函数）。
// English: Just scan for the minimum value, mirroring the built-in min in Python.
int findMin(int* nums, int numsSize) {
    int m = nums[0];
    for (int i = 1; i < numsSize; i++) {
        if (nums[i] < m) m = nums[i];
    }
    return m;
}
