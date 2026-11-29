// 260. Single Number III
#include "common.h"

// 统计每个元素出现次数，返回只出现一次的两个数（按首次出现顺序，与 Counter 一致）
#define HSZ 65536
static int h_key[HSZ], h_cnt[HSZ], h_used[HSZ], h_order[HSZ], h_norder;
static unsigned long hhash(int k) { return ((unsigned long)(k + 1000000007LL)) % HSZ; }

static void bump(int k) {
    unsigned long p = hhash(k);
    while (h_used[p]) {
        if (h_key[p] == k) { h_cnt[p]++; return; }
        p = (p + 1) % HSZ;
    }
    h_used[p] = 1; h_key[p] = k; h_cnt[p] = 1;
    h_order[h_norder++] = k;  // 记录首次出现顺序
}

int* singleNumber(int* nums, int numsSize, int* returnSize) {
    memset(h_used, 0, sizeof(h_used));
    h_norder = 0;
    for (int i = 0; i < numsSize; i++) bump(nums[i]);

    int* res = (int*)malloc(sizeof(int) * 2);
    *returnSize = 0;
    for (int i = 0; i < h_norder; i++) {
        int k = h_order[i];
        unsigned long p = hhash(k);
        while (h_key[p] != k) p = (p + 1) % HSZ;
        if (h_cnt[p] == 1) res[(*returnSize)++] = k;
    }
    return res;
}
