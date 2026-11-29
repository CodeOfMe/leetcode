// 665. Non-decreasing Array
#include "common.h"

// 检查最多修改一个元素能否使数组非递减。
// 忠实还原 Python：找到首个 nums[i] > nums[i+1]，尝试把 nums[i] 改成 nums[i+1]
// 或把 nums[i+1] 改成 nums[i]，两种修正后若都仍非有序则返回 false。
static bool is_sorted(int* a, int n) {
    for (int i = 0; i + 1 < n; i++) if (a[i] > a[i + 1]) return false;
    return true;
}

bool checkPossibility(int* nums, int numsSize) {
    for (int i = 0; i + 1 < numsSize; i++) {
        if (nums[i] > nums[i + 1]) {
            int* mod1 = (int*)malloc(sizeof(int) * numsSize);
            int* mod2 = (int*)malloc(sizeof(int) * numsSize);
            memcpy(mod1, nums, sizeof(int) * numsSize);
            memcpy(mod2, nums, sizeof(int) * numsSize);
            mod1[i] = nums[i + 1];
            mod2[i + 1] = nums[i];
            bool ok1 = is_sorted(mod1, numsSize);
            bool ok2 = is_sorted(mod2, numsSize);
            free(mod1); free(mod2);
            if (!ok1 && !ok2) return false;
        }
    }
    return true;
}
