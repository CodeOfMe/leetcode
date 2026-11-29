// 128. Longest Consecutive Sequence
#include "common.h"

// 用开放寻址线性探测哈希集合，忠实还原 Python 转 set 去重后 O(n) 查找的思路

// 在容量 cap(2 的幂) 的集合中查找 k 是否存在
static int hContains(int* keys, int* used, int cap, int k) {
    long long p = ((long long)(k ^ (k >> 16)) * 2654435761LL) & (cap - 1);
    while (used[p]) {
        if (keys[p] == k) return 1;
        p = (p + 1) & (cap - 1);
    }
    return 0;
}

static void hInsert(int* keys, int* used, int cap, int k) {
    long long p = ((long long)(k ^ (k >> 16)) * 2654435761LL) & (cap - 1);
    while (used[p]) {
        if (keys[p] == k) return;        // 去重
        p = (p + 1) & (cap - 1);
    }
    used[p] = 1; keys[p] = k;
}

int longestConsecutive(int* nums, int numsSize) {
    // 取容量为不小于 2*numsSize 的 2 的幂，保证装载率 <= 0.5
    int cap = 1;
    while (cap < 2 * numsSize + 1) cap <<= 1;
    int* keys = (int*)calloc(cap, sizeof(int));
    int* used = (int*)calloc(cap, sizeof(int));
    for (int i = 0; i < numsSize; i++) hInsert(keys, used, cap, nums[i]);

    int res = 0;
    for (int i = 0; i < numsSize; i++) {
        int num = nums[i];
        // num-1 不在集合中，说明 num 是某段连续序列的起点
        if (!hContains(keys, used, cap, num - 1)) {
            int cur = 1;
            while (hContains(keys, used, cap, num + 1)) { num++; cur++; }
            if (cur > res) res = cur;
        }
    }
    free(keys); free(used);
    return res;
}
