// 407. Trapping Rain Water II
#include "common.h"

// 优先队列（小根堆）元素：高度与坐标
typedef struct { int h, i, j; } Cell;

typedef struct {
    Cell* a;
    int size;
} MinHeap;

static void heap_push(MinHeap* hp, Cell c) {
    int k = hp->size++;
    hp->a[k] = c;
    // 上滤
    while (k > 0) {
        int p = (k - 1) / 2;
        if (hp->a[p].h <= hp->a[k].h) break;
        Cell t = hp->a[p]; hp->a[p] = hp->a[k]; hp->a[k] = t;
        k = p;
    }
}

static Cell heap_pop(MinHeap* hp) {
    Cell top = hp->a[0];
    hp->a[0] = hp->a[--hp->size];
    // 下滤
    int k = 0;
    while (1) {
        int l = 2 * k + 1, r = 2 * k + 2, s = k;
        if (l < hp->size && hp->a[l].h < hp->a[s].h) s = l;
        if (r < hp->size && hp->a[r].h < hp->a[s].h) s = r;
        if (s == k) break;
        Cell t = hp->a[s]; hp->a[s] = hp->a[k]; hp->a[k] = t;
        k = s;
    }
    return top;
}

// 计算给定高度地图中的雨水量
int trapRainWater(int** heightMap, int heightMapSize, int* heightMapColSize) {
    int m = heightMapSize;
    int n = (m > 0) ? heightMapColSize[0] : 0;
    if (m < 3 || n < 3) return 0;

    MinHeap hp;
    hp.a = (Cell*)malloc(sizeof(Cell) * m * n);
    hp.size = 0;
    long long trapped = 0;

    // 将外圈的格子加入堆中，并标记为已访问（-1）
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (i == 0 || i == m - 1 || j == 0 || j == n - 1) {
                Cell c; c.h = heightMap[i][j]; c.i = i; c.j = j;
                heap_push(&hp, c);
                heightMap[i][j] = -1;
            }
        }
    }

    const int dx[4] = {1, -1, 0, 0};
    const int dy[4] = {0, 0, 1, -1};

    // 处理堆中的每一个格子
    while (hp.size > 0) {
        Cell cur = heap_pop(&hp);
        for (int d = 0; d < 4; d++) {
            int x = cur.i + dx[d], y = cur.j + dy[d];
            // 检查是否为内部格子且未访问
            if (x > 0 && x < m - 1 && y > 0 && y < n - 1 && heightMap[x][y] != -1) {
                int nh = heightMap[x][y];
                // 计算并累加能存储的水量
                if (cur.h > nh) trapped += cur.h - nh;
                // 将当前格子加入堆中（边界取较大者）
                Cell c; c.h = (nh > cur.h) ? nh : cur.h; c.i = x; c.j = y;
                heap_push(&hp, c);
                heightMap[x][y] = -1; // 标记为已访问
            }
        }
    }

    free(hp.a);
    return (int)trapped;
}
