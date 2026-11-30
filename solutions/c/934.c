// 934. Shortest Bridge
#include "common.h"

// 先把第一个岛屿 DFS 染成 -1 并入队，再 BFS 向外扩散直到碰到第二个岛屿。
static int** g_A;
static int g_n;
static int g_qx[10000], g_qy[10000], g_qn;

static void dfs(int i, int j) {
    g_A[i][j] = -1;
    g_qx[g_qn] = i; g_qy[g_qn] = j; g_qn++;
    static const int dx[4] = {-1, 1, 0, 0};
    static const int dy[4] = {0, 0, -1, 1};
    for (int k = 0; k < 4; k++) {
        int x = i + dx[k], y = j + dy[k];
        if (x >= 0 && x < g_n && y >= 0 && y < g_n && g_A[x][y] == 1) dfs(x, y);
    }
}

int shortestBridge(int** A, int ASize, int* AColSize) {
    g_A = A; g_n = ASize; g_qn = 0;
    int found = 0;
    for (int i = 0; i < g_n && !found; i++)
        for (int j = 0; j < g_n && !found; j++)
            if (A[i][j]) { dfs(i, j); found = 1; }

    static const int dx[4] = {-1, 1, 0, 0};
    static const int dy[4] = {0, 0, -1, 1};
    int step = 0;
    while (1) {
        int newn = 0;
        static int nx[10000], ny[10000];
        for (int k = 0; k < g_qn; k++) {
            int i = g_qx[k], j = g_qy[k];
            for (int d = 0; d < 4; d++) {
                int x = i + dx[d], y = j + dy[d];
                if (x >= 0 && x < g_n && y >= 0 && y < g_n) {
                    if (g_A[x][y] == 1) return step;
                    if (g_A[x][y] == 0) {
                        g_A[x][y] = -1;
                        nx[newn] = x; ny[newn] = y; newn++;
                    }
                }
            }
        }
        step++;
        for (int k = 0; k < newn; k++) { g_qx[k] = nx[k]; g_qy[k] = ny[k]; }
        g_qn = newn;
    }
}
