// 213. House Robber II
#include "common.h"

// 对一段线性房屋做"打家劫舍"DP（原地修改输入数组副本）。
static int dp(int* nums, int len) {
    if (len <= 2) {
        int mx = 0;
        for (int i = 0; i < len; i++) if (nums[i] > mx) mx = nums[i];
        return mx;  // max(nums or [0])
    }
    nums[2] += nums[0];
    for (int i = 3; i < len; i++) {
        int a = nums[i - 2], b = nums[i - 3];
        nums[i] += (a > b ? a : b);
    }
    return nums[len - 1] > nums[len - 2] ? nums[len - 1] : nums[len - 2];
}

int rob(int* nums, int numsSize) {
    if (numsSize == 1) return nums[0];
    // dp(nums[:-1]) 与 dp(nums[1:])，各自在副本上计算
    int* a = (int*)malloc(sizeof(int) * (numsSize > 0 ? numsSize : 1));
    int* b = (int*)malloc(sizeof(int) * (numsSize > 0 ? numsSize : 1));
    for (int i = 0; i < numsSize - 1; i++) a[i] = nums[i];
    for (int i = 1; i < numsSize; i++) b[i - 1] = nums[i];
    int r1 = dp(a, numsSize - 1);
    int r2 = dp(b, numsSize - 1);
    free(a); free(b);
    return r1 > r2 ? r1 : r2;
}
