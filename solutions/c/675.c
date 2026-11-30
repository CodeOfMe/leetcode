// 675. Cut Off Trees for Golf Event
#include "common.h"

// 从起点 (sr,sc) 到终点 (tr,tc) 的最短步数（0 为障碍不可走）。
// 用 0-1 BFS：向目标方向走的边权 0（队首插入），远离的边权 1（队尾插入）。
static int hadlocks(int** forest, int forestSize, int* forestColSize,
                    int sr, int sc, int tr, int tc) {
    int R = forestSize, C = forestColSize[0];
    int total = R * C;
    char* processed = (char*)calloc(total, 1);
    // 双端队列用数组实现，头尾都能插；容量取 9*total 覆盖最坏入队次数。
    int cap = total * 9 + 16;
    int* dq = (int*)malloc(sizeof(int) * cap);
    int* det = (int*)malloc(sizeof(int) * cap);
    int head = cap / 2, tail = cap / 2; // 从中间开始，允许向两边扩展
    // 初始 (0 绕路, sr, sc)
    dq[head] = sr * C + sc; det[head] = 0; head--; // 约定 head 指向空槽，先放再退
    tail++; // 尾指针后移
    // 修正：用一个计数与环形不够，直接用足够数组 + head/tail 线性即可
    // 重新组织：用数组做 deque，front 在 head+1
    int ans = -1;
    while (head + 1 < tail) {
        head++;
        int cell = dq[head]; int detours = det[head];
        int r = cell / C, c = cell % C;
        if (processed[r * C + c]) continue;
        processed[r * C + c] = 1;
        if (r == tr && c == tc) { ans = abs(sr - tr) + abs(sc - tc) + 2 * detours; break; }
        // 四个方向，closer 表示该步是否更接近目标
        int nr, nc, closer;
        nr = r - 1; nc = c; closer = (r > tr);
        if (nr >= 0 && nr < R && nc >= 0 && nc < C && forest[nr][nc]) {
            if (closer) { head--; dq[head] = nr * C + nc; det[head] = detours; }
            else { dq[tail] = nr * C + nc; det[tail] = detours + 1; tail++; }
        }
        nr = r + 1; nc = c; closer = (r < tr);
        if (nr >= 0 && nr < R && nc >= 0 && nc < C && forest[nr][nc]) {
            if (closer) { head--; dq[head] = nr * C + nc; det[head] = detours; }
            else { dq[tail] = nr * C + nc; det[tail] = detours + 1; tail++; }
        }
        nr = r; nc = c - 1; closer = (c > tc);
        if (nr >= 0 && nr < R && nc >= 0 && nc < C && forest[nr][nc]) {
            if (closer) { head--; dq[head] = nr * C + nc; det[head] = detours; }
            else { dq[tail] = nr * C + nc; det[tail] = detours + 1; tail++; }
        }
        nr = r; nc = c + 1; closer = (c < tc);
        if (nr >= 0 && nr < R && nc >= 0 && nc < C && forest[nr][nc]) {
            if (closer) { head--; dq[head] = nr * C + nc; det[head] = detours; }
            else { dq[tail] = nr * C + nc; det[tail] = detours + 1; tail++; }
        }
    }
    free(processed); free(dq); free(det);
    return ans;
}

// 三元组比较（按高度、行、列排序）。
static int cmpTree(const void* a, const void* b) {
    const int* x = (const int*)a;
    const int* y = (const int*)b;
    if (x[0] != y[0]) return x[0] - y[0];
    if (x[1] != y[1]) return x[1] - y[1];
    return x[2] - y[2];
}

int cutOffTree(int** forest, int forestSize, int* forestColSize) {
    int R = forestSize, C = forestColSize[0];
    int** trees = (int**)malloc(sizeof(int*) * R * C);
    int tn = 0;
    for (int r = 0; r < R; r++) {
        for (int c = 0; c < C; c++) {
            if (forest[r][c] > 1) {
                int* t = (int*)malloc(sizeof(int) * 3);
                t[0] = forest[r][c]; t[1] = r; t[2] = c;
                trees[tn++] = t;
            }
        }
    }
    qsort(trees, tn, sizeof(int*), cmpTree);
    int sr = 0, sc = 0, ans = 0;
    for (int i = 0; i < tn; i++) {
        int tr = trees[i][1], tc = trees[i][2];
        int d = hadlocks(forest, R, forestColSize, sr, sc, tr, tc);
        if (d < 0) { ans = -1; break; }
        ans += d;
        sr = tr; sc = tc;
    }
    for (int i = 0; i < tn; i++) free(trees[i]);
    free(trees);
    return ans;
}
