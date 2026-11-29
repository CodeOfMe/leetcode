// 778. Swim in Rising Water
#include "common.h"

// 最小堆 (d,i,j)，从起点出发每次取当前高度最小且未访问的格子。
typedef struct { int d, i, j; } Node;

static void heap_push(Node* h, int* sz, Node v) {
    int k = (*sz)++;
    h[k] = v;
    while (k > 0) {
        int p = (k - 1) / 2;
        if (h[p].d <= h[k].d) break;
        Node t = h[p]; h[p] = h[k]; h[k] = t;
        k = p;
    }
}
static Node heap_pop(Node* h, int* sz) {
    Node top = h[0];
    h[0] = h[--(*sz)];
    int k = 0;
    while (1) {
        int l = 2 * k + 1, r = 2 * k + 2, s = k;
        if (l < *sz && h[l].d < h[s].d) s = l;
        if (r < *sz && h[r].d < h[s].d) s = r;
        if (s == k) break;
        Node t = h[s]; h[s] = h[k]; h[k] = t;
        k = s;
    }
    return top;
}

int swimInWater(int** grid, int gridSize, int* gridColSize) {
    int n = gridSize;
    Node* heap = (Node*)malloc(sizeof(Node) * n * n);
    int sz = 0;
    bool* visited = (bool*)calloc(n * n, sizeof(bool));
    int res = 0;
    heap_push(heap, &sz, (Node){grid[0][0], 0, 0});
    while (1) {
        Node cur = heap_pop(heap, &sz);
        int d = cur.d, i = cur.i, j = cur.j;
        if (d > res) res = d;
        if (i == n - 1 && j == n - 1) { free(heap); free(visited); return res; }
        int dx[4] = {-1, 1, 0, 0}, dy[4] = {0, 0, -1, 1};
        for (int k = 0; k < 4; k++) {
            int x = i + dx[k], y = j + dy[k];
            if (x >= 0 && x < n && y >= 0 && y < n && !visited[x * n + y]) {
                visited[x * n + y] = true;
                heap_push(heap, &sz, (Node){grid[x][y], x, y});
            }
        }
    }
}
