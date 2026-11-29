// 864. Shortest Path to Get All Keys
#include "common.h"

// 状态压缩 BFS 的最小堆元素：(moves, x, y, state)
typedef struct { int moves, x, y, state; } SNode;

static void hpush(SNode* h, int* sz, SNode v) {
    int i = (*sz)++;
    h[i] = v;
    while (i > 0) {
        int p = (i - 1) / 2;
        if (h[p].moves <= h[i].moves) break;
        SNode t = h[p]; h[p] = h[i]; h[i] = t;
        i = p;
    }
}

static SNode hpop(SNode* h, int* sz) {
    SNode top = h[0];
    h[0] = h[--(*sz)];
    int i = 0;
    while (1) {
        int l = 2*i+1, r = 2*i+2, s = i;
        if (l < *sz && h[l].moves < h[s].moves) s = l;
        if (r < *sz && h[r].moves < h[s].moves) s = r;
        if (s == i) break;
        SNode t = h[s]; h[s] = h[i]; h[i] = t;
        i = s;
    }
    return top;
}

// 访问标记：state(64) * m(<=50) * n(<=50)，用堆分配避免栈溢出
int shortestPathAllKeys(char** grid, int gridSize, int* gridColSize) {
    int m = gridSize, n = gridColSize[0];
    int final = 0, si = 0, sj = 0;
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            char ch = grid[i][j];
            if (ch >= 'a' && ch <= 'f') final |= 1 << (ch - 'a');
            else if (ch == '@') { si = i; sj = j; }
        }
    }
    int keyN = 6, cells = m * n;
    int total = (1 << keyN) * cells;
    char* memo = (char*)calloc(total, 1); // 记录已访问的 (state,x,y)
    SNode* heap = (SNode*)malloc(sizeof(SNode) * (total + 1));
    int sz = 0;
    SNode start; start.moves = 0; start.x = si; start.y = sj; start.state = 0;
    hpush(heap, &sz, start);

    int dx[4] = {-1, 1, 0, 0}, dy[4] = {0, 0, -1, 1};
    while (sz > 0) {
        SNode cur = hpop(heap, &sz);
        if (cur.state == final) { free(memo); free(heap); return cur.moves; }
        for (int d = 0; d < 4; d++) {
            int x = cur.x + dx[d], y = cur.y + dy[d];
            if (x < 0 || x >= m || y < 0 || y >= n) continue;
            char ch = grid[x][y];
            if (ch == '#') continue;
            // 遇到锁门但没拿到对应钥匙则跳过
            if (ch >= 'A' && ch <= 'F' && !(cur.state & (1 << (ch - 'A')))) continue;
            int newState = cur.state;
            if (ch >= 'a' && ch <= 'f') newState |= 1 << (ch - 'a');
            long long code = ((long long)newState * cells) + (long long)x * n + y;
            if (!memo[code]) {
                memo[code] = 1;
                SNode nx; nx.moves = cur.moves + 1; nx.x = x; nx.y = y; nx.state = newState;
                hpush(heap, &sz, nx);
            }
        }
    }
    free(memo); free(heap);
    return -1;
}
