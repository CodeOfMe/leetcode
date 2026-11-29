// 1263. Minimum Moves to Move a Box to Their Target Location
#include "common.h"

// 状态：人物位置 (px,py)、箱子位置 (bx,by)，moves 为推箱次数，f = moves + 启发式
typedef struct { int f, moves, px, py, bx, by; } Node;

// 小顶堆（按 f），忠实还原 Python 的 heapq A* 搜索
typedef struct { Node* a; int n, cap; } Heap;

static void heap_push(Heap* h, Node x) {
    if (h->n == h->cap) { h->cap = h->cap ? h->cap * 2 : 64; h->a = realloc(h->a, h->cap * sizeof(Node)); }
    h->a[h->n] = x;
    int i = h->n++;
    while (i > 0) {
        int p = (i - 1) / 2;
        if (h->a[p].f <= h->a[i].f) break;
        Node t = h->a[p]; h->a[p] = h->a[i]; h->a[i] = t; i = p;
    }
}

static Node heap_pop(Heap* h) {
    Node top = h->a[0];
    h->a[0] = h->a[--h->n];
    int i = 0;
    while (1) {
        int l = 2 * i + 1, r = 2 * i + 2, s = i;
        if (l < h->n && h->a[l].f < h->a[s].f) s = l;
        if (r < h->n && h->a[r].f < h->a[s].f) s = r;
        if (s == i) break;
        Node t = h->a[s]; h->a[s] = h->a[i]; h->a[i] = t; i = s;
    }
    return top;
}

// 已访问的 (px,py,bx,by) 四元组集合，用开放寻址哈希
typedef struct { long long* s; int n, cap; } Vis;

static int vis_contains(Vis* v, long long key) {
    if (v->cap == 0) return 0;
    int mask = v->cap - 1;
    int i = (int)(key & mask);
    while (v->s[i] != -1) {
        if (v->s[i] == key) return 1;
        i = (i + 1) & mask;
    }
    return 0;
}

static void vis_add(Vis* v, long long key) {
    if (v->n * 2 >= v->cap) {
        int oldcap = v->cap; long long* old = v->s;
        v->cap = v->cap ? v->cap * 2 : 1024;
        v->s = malloc(v->cap * sizeof(long long));
        for (int i = 0; i < v->cap; i++) v->s[i] = -1;
        v->n = 0;
        for (int j = 0; j < oldcap; j++) {
            if (old[j] != -1) {
                int mask = v->cap - 1; int i = (int)(old[j] & mask);
                while (v->s[i] != -1) i = (i + 1) & mask;
                v->s[i] = old[j]; v->n++;
            }
        }
        free(old);
    }
    int mask = v->cap - 1;
    int i = (int)(key & mask);
    while (v->s[i] != -1) i = (i + 1) & mask;
    v->s[i] = key; v->n++;
}

int minPushBox(char** grid, int gridSize, int* gridColSize) {
    int m = gridSize, n = gridColSize[0];
    int tX, tY, bX, bY, pX, pY;
    for (int r = 0; r < m; r++)
        for (int c = 0; c < n; c++) {
            if (grid[r][c] == 'T') { tX = r; tY = c; }
            if (grid[r][c] == 'B') { bX = r; bY = c; }
            if (grid[r][c] == 'S') { pX = r; pY = c; }
        }

    Heap heap = {0};
    Vis vis = {0};
    for (int i = 0; i < vis.cap; i++) vis.s[i] = -1;

    int h0 = abs(tX - bX) + abs(tY - bY);
    heap_push(&heap, (Node){h0, 0, pX, pY, bX, bY});

    int dirs[4][2] = {{0,1},{1,0},{-1,0},{0,-1}};
    while (heap.n > 0) {
        Node cur = heap_pop(&heap);
        if (cur.bx == tX && cur.by == tY) return cur.moves;
        long long key = (((((long long)cur.px * n + cur.py) * m + cur.bx) * n) + cur.by);
        if (!vis_contains(&vis, key)) {
            vis_add(&vis, key);
            for (int d = 0; d < 4; d++) {
                int dx = dirs[d][0], dy = dirs[d][1];
                int npX = cur.px + dx, npY = cur.py + dy;
                if (npX < 0 || npX >= m || npY < 0 || npY >= n || grid[npX][npY] == '#') continue;
                int nbX = cur.bx, nbY = cur.by;
                if (npX == cur.bx && npY == cur.by) {
                    nbX = cur.bx + dx; nbY = cur.by + dy;
                    if (nbX < 0 || nbX >= m || nbY < 0 || nbY >= n || grid[nbX][nbY] == '#') continue;
                    int nm = cur.moves + 1;
                    int f = nm + (abs(tX - nbX) + abs(tY - nbY));
                    heap_push(&heap, (Node){f, nm, npX, npY, nbX, nbY});
                } else {
                    int f = cur.moves + (abs(tX - cur.bx) + abs(tY - cur.by));
                    heap_push(&heap, (Node){f, cur.moves, npX, npY, cur.bx, cur.by});
                }
            }
        }
    }
    return -1;
}
