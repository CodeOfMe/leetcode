// 747. Largest Number At Least Twice of Others
#include "common.h"

// 找最大值 mx，检查其余元素是否都 <= mx/2（用 num*2 <= mx 避免整除）。
// 满足则返回最大值索引，否则 -1。
int dominantIndex(int* nums, int numsSize) {
    int mx = nums[0], idx = 0;
    for (int i = 1; i < numsSize; i++) {
        if (nums[i] > mx) { mx = nums[i]; idx = i; }
    }
    for (int i = 0; i < numsSize; i++) {
        if (nums[i] < mx && (long long)nums[i] * 2 > mx) return -1;
    }
    return idx;
}
