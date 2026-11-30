// 218. The Skyline Problem
#include "common.h"

// 事件：(x, negH, R)。开始时 negH=-H，结束时 negH=0。排序模仿 Python 的 tuple 排序：
// 先按 x，再按 negH（负高度在前=开始事件在前，与 Python 行为一致）。
typedef struct { int x, negH, r; } Ev;

static int cmp_ev(const void* a, const void* b) {
    const Ev* p = (const Ev*)a; const Ev* q = (const Ev*)b;
    if (p->x != q->x) return (p->x < q->x) ? -1 : 1;
    if (p->negH != q->negH) return (p->negH < q->negH) ? -1 : 1;
    return 0;
}

// 小顶堆按 negH 排序（negH 越小表示楼越高）。堆里存 (negH, r) 两个平行数组。
static void heap_push(int* hn, int* hr, int* sz, int negH, int r) {
    int i = (*sz)++;
    hn[i] = negH; hr[i] = r;
    while (i > 0) {
        int parent = (i - 1) / 2;
        if (hn[parent] <= hn[i]) break;
        int t = hn[parent]; hn[parent] = hn[i]; hn[i] = t;
        t = hr[parent]; hr[parent] = hr[i]; hr[i] = t;
        i = parent;
    }
}
static void heap_pop(int* hn, int* hr, int* sz) {
    int last = --(*sz);
    hn[0] = hn[last]; hr[0] = hr[last];
    int i = 0;
    for (;;) {
        int l = 2 * i + 1, r = 2 * i + 2, s = i;
        if (l < *sz && hn[l] < hn[s]) s = l;
        if (r < *sz && hn[r] < hn[s]) s = r;
        if (s == i) break;
        int t = hn[s]; hn[s] = hn[i]; hn[i] = t;
        t = hr[s]; hr[s] = hr[i]; hr[i] = t;
        i = s;
    }
}

int** getSkyline(int** buildings, int buildingsSize, int* returnSize, int** returnColumnSizes) {
    int m = buildingsSize;
    Ev* ev = (Ev*)malloc(sizeof(Ev) * (2 * m + 1));
    int ec = 0;
    // 开始事件 (L, -H, R)
    for (int i = 0; i < m; i++) {
        int L = buildings[i][0], R = buildings[i][1], H = buildings[i][2];
        ev[ec].x = L; ev[ec].negH = -H; ev[ec].r = R; ec++;
    }
    // 结束事件 (R, 0, 0)；重复的 R 无害，处理时不会额外产出关键点
    for (int i = 0; i < m; i++) {
        int R = buildings[i][1];
        ev[ec].x = R; ev[ec].negH = 0; ev[ec].r = 0; ec++;
    }
    qsort(ev, ec, sizeof(Ev), cmp_ev);

    // 结果用动态数组收集，res 从虚拟 [0,0] 开始（lastH=0），最终去掉虚拟头
    int* rx = (int*)malloc(sizeof(int) * (ec + 1));
    int* rh = (int*)malloc(sizeof(int) * (ec + 1));
    int rc = 0;
    int lastH = 0; // 对应 Python res[-1][1] 初值 0

    int* hn = (int*)malloc(sizeof(int) * (m + 2));
    int* hr = (int*)malloc(sizeof(int) * (m + 2));
    int hsz = 1; hn[0] = 0; hr[0] = INT_MAX; // 哨兵 (0, inf)

    for (int i = 0; i < ec; i++) {
        int x = ev[i].x, negH = ev[i].negH, R = ev[i].r;
        while (x >= hr[0]) heap_pop(hn, hr, &hsz);
        if (negH != 0) heap_push(hn, hr, &hsz, negH, R);
        if (lastH + hn[0] != 0) {
            rx[rc] = x; rh[rc] = -hn[0]; rc++;
            lastH = -hn[0];
        }
    }

    int** res = (int*)malloc(sizeof(int*) * rc);
    *returnColumnSizes = (int*)malloc(sizeof(int) * rc);
    for (int i = 0; i < rc; i++) {
        res[i] = (int*)malloc(sizeof(int) * 2);
        res[i][0] = rx[i]; res[i][1] = rh[i];
        (*returnColumnSizes)[i] = 2;
    }
    *returnSize = rc;
    free(ev); free(rx); free(rh); free(hn); free(hr);
    return res;
}
