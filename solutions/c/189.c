// 189. Rotate Array
#include "common.h"

static void reverse(int* a, int l, int r) {
    while (l < r) { int t = a[l]; a[l] = a[r]; a[r] = t; l++; r--; }
}

// 原地右旋 k 位（等价于 Python 的 nums[-n:]+nums[:-n]），用三次反转实现
void rotate(int* nums, int numsSize, int k) {
    int n = k % numsSize;
    if (n == 0) return;
    reverse(nums, 0, numsSize - 1);
    reverse(nums, 0, n - 1);
    reverse(nums, n, numsSize - 1);
}
