// 132. Palindrome Partitioning II
#include "common.h"

// 判断 s[i..j]（含）是否回文
static bool isPalRange(const char* s, int i, int j) {
    while (i < j) { if (s[i] != s[j]) return false; i++; j--; }
    return true;
}

// 简单二叉小根堆
static void heapPush(long long* h, int* sz, long long v) {
    int i = (*sz)++;
    h[i] = v;
    while (i > 0) {
        int p = (i - 1) / 2;
        if (h[p] <= h[i]) break;
        long long t = h[p]; h[p] = h[i]; h[i] = t; i = p;
    }
}
static long long heapPop(long long* h, int* sz) {
    long long top = h[0];
    h[0] = h[--(*sz)];
    int i = 0;
    while (1) {
        int l = 2 * i + 1, r = 2 * i + 2, m = i;
        if (l < *sz && h[l] < h[m]) m = l;
        if (r < *sz && h[r] < h[m]) m = r;
        if (m == i) break;
        long long t = h[m]; h[m] = h[i]; h[i] = t; i = m;
    }
    return top;
}

// 忠实移植 Python 的优先队列 BFS：状态 (cuts, -pos)。
// 打包 key = cuts*base + (n - pos)，base=n+1，使排序等价于按 (cuts, -pos) 升序。
int minCut(const char* s) {
    int n = (int)strlen(s);
    if (n == 0) return 0;
    int base = n + 1;

    // pal[i] 记录从 i 出发所有回文子串的结束位置 j+1
    int** pal = (int**)malloc(sizeof(int*) * n);
    int* palCnt = (int*)calloc(n, sizeof(int));
    for (int i = 0; i < n; i++) {
        int* tmp = (int*)malloc(sizeof(int) * (n - i));
        int c = 0;
        for (int j = i; j < n; j++)
            if (isPalRange(s, i, j)) tmp[c++] = j + 1;
        pal[i] = tmp; palCnt[i] = c;
    }

    long long* heap = (long long*)malloc(sizeof(long long) * ((size_t)n * n + 4));
    int hsz = 0;
    long long startKey = (long long)0 * base + (n - 0);   // (cuts=0, pos=0)
    heapPush(heap, &hsz, startKey);

    // used 集合：char 数组按 key 标记是否入过堆，key 上界 (n+1)*base
    char* used = (char*)calloc((size_t)(n + 1) * base, 1);
    used[startKey] = 1;

    while (hsz > 0) {
        long long key = heapPop(heap, &hsz);
        int cuts = (int)(key / base);
        int pos = n - (int)(key % base);

        // 到达末尾：返回切割次数减一（最后一刀不需要）
        if (pos == n) { free(used); return cuts - 1; }

        for (int t = 0; t < palCnt[pos]; t++) {
            int j = pal[pos][t];
            long long nk = (long long)(cuts + 1) * base + (n - j);
            if (!used[nk]) {
                used[nk] = 1;
                heapPush(heap, &hsz, nk);
            }
        }
    }
    free(used);
    return 0;
}
