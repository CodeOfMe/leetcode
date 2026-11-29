// 15. 3Sum
#include "common.h"

// 排序后用双指针，配合去重集合 res_set 避免重复三元组（忠实还原 Python）
static int cmpInt(const void* a, const void* b) {
    return (*(const int*)a) - (*(const int*)b);
}

int** threeSum(int* nums, int numsSize, int* returnSize, int** returnColumnSizes) {
    qsort(nums, numsSize, sizeof(int), cmpInt);
    int** res = (int**)malloc(sizeof(int*) * (numsSize + 1) * (numsSize + 1));
    int res_cnt = 0;
    // 去重集合：把三元组编码到 long long 里线性查重（数据量小，足够）
    long long* seen = (long long*)malloc(sizeof(long long) * (numsSize + 1) * (numsSize + 1));
    int seen_cnt = 0;

    for (int i = 0; i + 2 < numsSize; i++) {
        int l = i + 1, r = numsSize - 1;
        while (l < r) {
            int sm = nums[i] + nums[l] + nums[r];
            if (sm < 0) l++;
            else if (sm > 0) r--;
            else {
                long long code = ((long long)(nums[i] + 1000000) << 42)
                               ^ ((long long)(nums[l] + 1000000) << 21)
                               ^ ((long long)(nums[r] + 1000000));
                int dup = 0;
                for (int k = 0; k < seen_cnt; k++) if (seen[k] == code) { dup = 1; break; }
                if (!dup) {
                    seen[seen_cnt++] = code;
                    int* t = (int*)malloc(sizeof(int) * 3);
                    t[0] = nums[i]; t[1] = nums[l]; t[2] = nums[r];
                    res[res_cnt++] = t;
                }
                l++; r--;
            }
        }
    }
    *returnSize = res_cnt;
    *returnColumnSizes = (int*)malloc(sizeof(int) * (res_cnt ? res_cnt : 1));
    for (int i = 0; i < res_cnt; i++) (*returnColumnSizes)[i] = 3;
    free(seen);
    return res;
}
