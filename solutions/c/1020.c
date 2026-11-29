// 1020. Number of Enclaves
#include "common.h"

static int g_m, g_n;
static int** g_A;

// DFS：从边界陆地出发，把连通的陆地全部置 0
static void dfs(int i, int j) {
    g_A[i][j] = 0;
    int dx[4] = {i - 1, i + 1, i, i};
    int dy[4] = {j, j, j - 1, j + 1};
    for (int k = 0; k < 4; k++) {
        int x = dx[k], y = dy[k];
        if (x >= 0 && x < g_m && y >= 0 && y < g_n && g_A[x][y]) {
            dfs(x, y);
        }
    }
}

int numEnclaves(int** A, int ASize, int* AColSize) {
    g_A = A; g_m = ASize; g_n = AColSize[0];
    for (int i = 0; i < g_m; i++) {
        for (int j = 0; j < g_n; j++) {
            if (A[i][j] == 1 && (i == 0 || j == 0 || i == g_m - 1 || j == g_n - 1)) {
                dfs(i, j);
            }
        }
    }
    int sum = 0;
    for (int i = 0; i < g_m; i++)
        for (int j = 0; j < g_n; j++)
            sum += A[i][j];
    return sum;
}
