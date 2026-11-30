// 354. Russian Doll Envelopes
#include "common.h"

// 忠实还原 Python 版：按宽度升序、高度降序排序后，对高度做最长递增子序列（二分 tails）。

typedef struct { int w, h; } Env;

static int cmp_env(const void *a, const void *b) {
    const Env *x = (const Env *)a, *y = (const Env *)b;
    if (x->w != y->w) return x->w - y->w;   // 宽度升序
    return y->h - x->h;                     // 高度降序
}

// bisect_left：在 tails[0..n) 找第一个 >= h 的下标
static int bisect_left(const int *tails, int n, int h) {
    int lo = 0, hi = n;
    while (lo < hi) {
        int m = lo + (hi - lo) / 2;
        if (tails[m] < h) lo = m + 1; else hi = m;
    }
    return lo;
}

int maxEnvelopes(int** envelopes, int envelopesSize, int* envelopesColSize) {
    (void)envelopesColSize;
    Env *e = (Env *)malloc(sizeof(Env) * (size_t)envelopesSize);
    for (int i = 0; i < envelopesSize; i++) {
        e[i].w = envelopes[i][0];
        e[i].h = envelopes[i][1];
    }
    qsort(e, (size_t)envelopesSize, sizeof(Env), cmp_env);

    int *tails = (int *)malloc(sizeof(int) * (size_t)envelopesSize);
    int n = 0;
    for (int i = 0; i < envelopesSize; i++) {
        int h = e[i].h;
        int pos = bisect_left(tails, n, h);
        if (pos == n) tails[n++] = h; // 找到更长的递增子序列
        else tails[pos] = h;          // 替换对应位置
    }
    int ans = n;
    free(e);
    free(tails);
    return ans;
}
