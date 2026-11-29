// 494. Target Sum
#include "common.h"

// 用开放寻址哈希表忠实还原 Python 里基于字典 {当前和: 方案数} 的逐元素转移：
// new_d[k+num]+=v; new_d[k-num]+=v。最终取和为 0 的方案数。
typedef struct { long long key; long long val; int used; } Entry;
#define TSIZE 4096
static long long hk(long long k) { return (k + (1LL<<31)) % TSIZE; }

static void tinit(Entry* t) { for (int i = 0; i < TSIZE; i++) t[i].used = 0; }
static long long* tfind(Entry* t, long long k) {
    long long p = hk(k);
    while (t[p].used) { if (t[p].key == k) return &t[p].val; p = (p + 1) % TSIZE; }
    t[p].used = 1; t[p].key = k; t[p].val = 0;
    return &t[p].val;
}

int findTargetSumWays(int* nums, int numsSize, int target) {
    Entry* cur = (Entry*)malloc(sizeof(Entry) * TSIZE);
    Entry* nxt = (Entry*)malloc(sizeof(Entry) * TSIZE);
    tinit(cur);
    *(tfind(cur, target)) = 1;   // 仿 Python：初始 d = {target: 1}
    for (int i = 0; i < numsSize; i++) {
        tinit(nxt);
        long long v = nums[i];
        for (int j = 0; j < TSIZE; j++) {
            if (cur[j].used) {
                *(tfind(nxt, cur[j].key + v)) += cur[j].val;
                *(tfind(nxt, cur[j].key - v)) += cur[j].val;
            }
        }
        memcpy(cur, nxt, sizeof(Entry) * TSIZE);
    }
    int ans = (int)*(tfind(cur, 0));
    free(cur); free(nxt);
    return ans;
}
