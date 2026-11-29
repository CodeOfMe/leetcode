// 18. 4Sum
#include "common.h"

static int cmpInt18(const void* a, const void* b) {
    return (*(const int*)a) - (*(const int*)b);
}

// 排序后双层循环 + 双指针，用集合去重（忠实还原 Python 的 res + res_set 思路）
int** fourSum(int* nums, int numsSize, int target, int* returnSize, int** returnColumnSizes) {
    qsort(nums, numsSize, sizeof(int), cmpInt18);
    int n = numsSize;
    int** res = (int**)malloc(sizeof(int*) * (n + 1) * (n + 1));
    int cnt = 0;

    for (int i = 0; i < n - 1; i++) {
        if (i > 0 && nums[i] == nums[i - 1]) continue;  // 跳过重复元素
        for (int j = i + 1; j < n; j++) {
            int l = j + 1, r = n - 1;
            while (l < r) {
                long long sm = (long long)nums[i] + nums[j] + nums[l] + nums[r];
                if (sm < target) l++;
                else if (sm > target) r--;
                else {
                    // 用已收集的四元组做去重（数据量小，线性比较即可，对应 res_set）
                    int dup = 0;
                    for (int k = 0; k < cnt; k++) {
                        int* q = res[k];
                        if (q[0] == nums[i] && q[1] == nums[j] && q[2] == nums[l] && q[3] == nums[r]) { dup = 1; break; }
                    }
                    if (!dup) {
                        int* t = (int*)malloc(sizeof(int) * 4);
                        t[0] = nums[i]; t[1] = nums[j]; t[2] = nums[l]; t[3] = nums[r];
                        res[cnt++] = t;
                    }
                    l++; r--;
                }
            }
        }
    }
    *returnSize = cnt;
    *returnColumnSizes = (int*)malloc(sizeof(int) * (cnt ? cnt : 1));
    for (int i = 0; i < cnt; i++) (*returnColumnSizes)[i] = 4;
    return res;
}
