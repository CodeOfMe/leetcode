// 1218. Longest Arithmetic Subsequence of Given Difference
#include "common.h"

// 用开放寻址线性探测哈希表，还原 Python 里 dp = Counter() 的 O(n) 解法
#define H1218 8192
static long long h1218(int k) { return ((long long)k + 1000000007LL) % H1218; }

static int get1218(int *hk, int *hv, int key) {
    long long p = h1218(key);
    while (hv[p] != -1) {
        if (hk[p] == key) return hv[p];
        p = (p + 1) % H1218;
    }
    return 0;
}

static void set1218(int *hk, int *hv, int key, int val) {
    long long p = h1218(key);
    while (hv[p] != -1) {
        if (hk[p] == key) { hv[p] = val; return; }
        p = (p + 1) % H1218;
    }
    hk[p] = key; hv[p] = val;
}

int longestSubsequence(int* arr, int arrSize, int d) {
    static int hk[H1218], hv[H1218];
    for (int i = 0; i < H1218; i++) { hk[i] = 0; hv[i] = -1; }
    int res = 0;
    for (int i = 0; i < arrSize; i++) {
        int a = arr[i];
        // dp[a] = max(dp[a], dp[a - d] + 1)
        int v = get1218(hk, hv, a);
        int cand = get1218(hk, hv, a - d) + 1;
        if (cand > v) v = cand;
        set1218(hk, hv, a, v);
        if (v > res) res = v;
    }
    return res;
}
