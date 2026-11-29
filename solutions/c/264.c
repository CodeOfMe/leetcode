// 264. Ugly Number II
#include "common.h"

// 用最小堆 + 去重集合逐个生成丑数，返回第 n 个（忠实还原 Python 的堆解法）
static void heapPush(long long* h, int* sz, long long v) {
    int i = (*sz)++;
    while (i > 0) {
        int p = (i - 1) / 2;
        if (h[p] <= v) break;
        h[i] = h[p]; i = p;
    }
    h[i] = v;
}
static long long heapPop(long long* h, int* sz) {
    long long top = h[0];
    h[0] = h[--(*sz)];   // 先把末尾元素放到根上，再向下调整
    if (*sz == 0) return top;
    int i = 0;
    while (1) {
        int l = 2 * i + 1, r = l + 1, sm = i;
        if (l < *sz && h[l] < h[sm]) sm = l;
        if (r < *sz && h[r] < h[sm]) sm = r;
        if (sm == i) break;
        long long t = h[i]; h[i] = h[sm]; h[sm] = t;   // 交换，保证与已放到根上的元素比较
        i = sm;
    }
    return top;
}

// used 集合：n 很小（LeetCode n<=1690），用开放寻址小哈希去重
#define HSZ 8192
static int used_key[HSZ], used_used[HSZ];
static unsigned long uhash(long long v) { return ((unsigned long)(v + 1000000007LL)) % HSZ; }
static int usedCheckAdd(long long v) {  // 已存在返回 1，否则插入并返回 0
    unsigned long p = uhash(v);
    while (used_used[p]) {
        if (used_key[p] == v) return 1;
        p = (p + 1) % HSZ;
    }
    used_used[p] = 1; used_key[p] = (int)v;
    return 0;
}

int nthUglyNumber(int n) {
    long long* heap = (long long*)malloc(sizeof(long long) * (3 * n + 8));
    memset(used_used, 0, sizeof(used_used));
    int hs = 0;
    long long ans = 1;
    heapPush(heap, &hs, 1);
    usedCheckAdd(1);

    long long ps[3] = {2, 3, 5};
    for (int i = 0; i < n; i++) {
        long long num = heapPop(heap, &hs);
        ans = num;
        for (int t = 0; t < 3; t++) {
            long long cand = ps[t] * num;
            if (!usedCheckAdd(cand)) heapPush(heap, &hs, cand);
        }
    }
    free(heap);
    return (int)ans;
}
