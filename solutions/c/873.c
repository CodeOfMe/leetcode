// 873. Length of Longest Fibonacci Subsequence
#include "common.h"

// 把斐波那契数对 (a,b) 打包成 64 位键，用开放寻址线性探测哈希表存 pair[(a,b)] 的长度
#define PCAP (1 << 21)
static uint64_t pkey[PCAP];
static int pval[PCAP];
static int pused[PCAP];

static uint64_t pack(int a, int b) {
    return ((uint64_t)(uint32_t)a << 32) | (uint32_t)b;
}

static int hfind(uint64_t k, int *found) {
    uint64_t p = ((uint64_t)k * 119954039000001ULL) % PCAP;
    while (pused[p]) {
        if (pkey[p] == k) { *found = 1; return pval[p]; }
        p = (p + 1) % PCAP;
    }
    *found = 0;
    return 0;
}

static void hset(uint64_t k, int v) {
    uint64_t p = ((uint64_t)k * 119954039000001ULL) % PCAP;
    while (pused[p]) {
        if (pkey[p] == k) { pval[p] = v; return; }
        p = (p + 1) % PCAP;
    }
    pused[p] = 1; pkey[p] = k; pval[p] = v;
}

// back 集合就是已遍历过的 A[0..i]，数组严格递增，用二分查找判断 val 是否存在
static int in_back(int *A, int i, int val) {
    int lo = 0, hi = i;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        if (A[mid] == val) return 1;
        if (A[mid] < val) lo = mid + 1; else hi = mid - 1;
    }
    return 0;
}

int lenLongestFibSubseq(int *A, int n) {
    memset(pused, 0, sizeof pused);
    int res = 0;
    for (int i = 0; i < n; i++) {
        int j = i + 1;
        long long mx = 2LL * A[i];
        while (j < n && A[j] < mx) {
            int found;
            int v = hfind(pack(A[j] - A[i], A[i]), &found);
            if (found) {
                // 前一对存在，长度加 1
                v = v + 1;
            } else {
                // 不存在：若差值在 back 中则初始为 3，否则为 2
                v = in_back(A, i, A[j] - A[i]) ? 3 : 2;
            }
            hset(pack(A[i], A[j]), v);
            if (v > res) res = v;
            j++;
        }
    }
    // 只有长度大于 2 才算斐波那契子序列
    return res > 2 ? res : 0;
}
