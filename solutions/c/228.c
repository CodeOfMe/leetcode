// 228. Summary Ranges
#include "common.h"

// 用 [start,end] 维护一个连续区间，断开时结算，末尾再结算一次
char** summaryRanges(int* nums, int numsSize, int* returnSize) {
    char** res = (char**)malloc(sizeof(char*) * (numsSize + 1));
    *returnSize = 0;
    if (numsSize == 0) return res;
    long long s0 = nums[0], s1 = 0;
    int has1 = 0;
    for (int i = 0; i < numsSize; i++) {
        long long num = nums[i];
        if (i > 0 && (long long)nums[i - 1] == num - 1) {
            s1 = num; has1 = 1;
        } else if (i > 0) {
            char* buf = (char*)malloc(32);
            if (has1) sprintf(buf, "%lld->%lld", s0, s1);
            else sprintf(buf, "%lld", s0);
            res[(*returnSize)++] = buf;
            s0 = num; has1 = 0;
        }
        if (i == numsSize - 1) {
            char* buf = (char*)malloc(32);
            if (has1) sprintf(buf, "%lld->%lld", s0, s1);
            else sprintf(buf, "%lld", s0);
            res[(*returnSize)++] = buf;
        }
    }
    return res;
}
