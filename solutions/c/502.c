// 502. IPO
#include "common.h"

// 仿 Python：new 为按资本要求排序的最小堆，pool 为按利润的最大堆（存负数）。
// 每次从 new 把 capital<=W 的项目移入 pool，再取最大利润累加到 W。

typedef struct { int c; int p; } Proj;  // (capital, profit) 最小堆按 capital

static void sift_up_min(Proj* h, int i) {
    while (i > 0) { int p = (i - 1) / 2; if (h[p].c <= h[i].c) break; Proj t = h[p]; h[p] = h[i]; h[i] = t; i = p; }
}
static void sift_down_min(Proj* h, int n, int i) {
    while (1) {
        int l = 2 * i + 1, r = 2 * i + 2, s = i;
        if (l < n && h[l].c < h[s].c) s = l;
        if (r < n && h[r].c < h[s].c) s = r;
        if (s == i) break;
        Proj t = h[s]; h[s] = h[i]; h[i] = t; i = s;
    }
}

static void sift_up_max(int* h, int i) {
    while (i > 0) { int p = (i - 1) / 2; if (h[p] >= h[i]) break; int t = h[p]; h[p] = h[i]; h[i] = t; i = p; }
}
static void sift_down_max(int* h, int n, int i) {
    while (1) {
        int l = 2 * i + 1, r = 2 * i + 2, s = i;
        if (l < n && h[l] > h[s]) s = l;
        if (r < n && h[r] > h[s]) s = r;
        if (s == i) break;
        int t = h[s]; h[s] = h[i]; h[i] = t; i = s;
    }
}

int findMaximizedCapital(int k, int w, int* profits, int profitsSize, int* capital, int capitalSize) {
    int n = capitalSize;
    Proj* newh = (Proj*)malloc(sizeof(Proj) * (n > 0 ? n : 1));
    int newn = 0;
    for (int i = 0; i < n; i++) { newh[newn].c = capital[i]; newh[newn].p = profits[i]; sift_up_min(newh, newn); newn++; }

    int* pool = (int*)malloc(sizeof(int) * (n > 0 ? n : 1));
    int pooln = 0;
    int W = w;

    for (int it = 0; it < k; it++) {
        while (newn > 0 && newh[0].c <= W) {
            int p = newh[0].p;
            // pop min from newh
            newh[0] = newh[newn - 1]; newn--; sift_down_min(newh, newn, 0);
            // push -p into pool (max heap)
            pool[pooln] = -p; sift_up_max(pool, pooln); pooln++;
        }
        if (pooln == 0) break;
        int p = -pool[0];
        pool[0] = pool[pooln - 1]; pooln--; sift_down_max(pool, pooln, 0);
        W += p;
    }
    free(newh); free(pool);
    return W;
}
