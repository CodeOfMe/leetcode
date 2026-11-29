// 952. Largest Component Size by Common Factor
#include "common.h"

static int parentArr[20000];

// 查找根节点，带路径压缩
static int findRoot(int i) {
    while (parentArr[i] != i) { parentArr[i] = parentArr[parentArr[i]]; i = parentArr[i]; }
    return i;
}

static long long fkeys[65536];
static int fvals[65536];
static void fmapInit(void) {
    for (int i = 0; i < 65536; i++) fvals[i] = -1;
}
static int fmapGet(long long k) { // 返回 v+1，不存在返回 0
    long long idx = k % 65536;
    while (fvals[idx] != -1) { if (fkeys[idx] == k) return fvals[idx] + 1; idx = (idx + 1) % 65536; }
    return 0;
}
static void fmapPut(long long k, int v) {
    long long idx = k % 65536;
    while (fvals[idx] != -1) { if (fkeys[idx] == k) { fvals[idx] = v; return; } idx = (idx + 1) % 65536; }
    fkeys[idx] = k; fvals[idx] = v;
}

// 对 n 分解质因数，结果写入 buf，返回个数（去重）
static int primeFactors(int n, int* buf) {
    int cnt = 0;
    if (n % 2 == 0) { buf[cnt++] = 2; while (n % 2 == 0) n /= 2; }
    for (int i = 3; (long long)i * i <= n; i += 2)
        if (n % i == 0) { buf[cnt++] = i; while (n % i == 0) n /= i; }
    if (n > 2) buf[cnt++] = n;
    return cnt;
}

int largestComponentSize(int* A, int ASize) {
    for (int i = 0; i < ASize; i++) parentArr[i] = i;
    fmapInit();
    int buf[64];
    for (int i = 0; i < ASize; i++) {
        int cnt = primeFactors(A[i], buf);
        for (int k = 0; k < cnt; k++) {
            int r = fmapGet(buf[k]);
            if (r != 0) {                       // 该质因数此前出现过，连通两者
                int j = r - 1;
                parentArr[findRoot(i)] = findRoot(j);
            }
            fmapPut(buf[k], i);
        }
    }
    // 统计各连通分量大小，取最大
    int best = 0;
    for (int i = 0; i < ASize; i++) {
        int rt = findRoot(i);
        int seen = fmapGet(((long long)1 << 40) | (unsigned)rt); // 借用同一张表计数
        fmapPut(((long long)1 << 40) | (unsigned)rt, seen);
        if (seen + 1 > best) best = seen + 1;
    }
    return best;
}
