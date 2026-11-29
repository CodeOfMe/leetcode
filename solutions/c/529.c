// 529. Minesweeper
#include "common.h"

// 忠实移植 Python 的 explore 深度优先搜索。visited 用一维 bool 数组记录已访问格子。
static char** g_board;
static int g_m, g_n;
static bool* g_visited;   // 大小 m*n

static void explore(int i, int j) {
    g_visited[i * g_n + j] = true;
    if (g_board[i][j] == 'M') {
        // 地雷，翻开为 X
        g_board[i][j] = 'X';
        return;
    }
    // 八个相邻方向
    static const int di[8] = {-1, 1, 0, 0, -1, -1, 1, 1};
    static const int dj[8] = {0, 0, -1, 1, -1, 1, 1, -1};
    int cnt = 0;
    int adj_i[8], adj_j[8], adj_n = 0;
    for (int d = 0; d < 8; d++) {
        int ni = i + di[d], nj = j + dj[d];
        if (ni >= 0 && ni < g_m && nj >= 0 && nj < g_n) {
            if (g_board[ni][nj] == 'M') {
                cnt++;
            } else if (!g_visited[ni * g_n + nj]) {
                adj_i[adj_n] = ni; adj_j[adj_n] = nj; adj_n++;
            }
        }
    }
    if (cnt == 0) {
        g_board[i][j] = 'B';
        for (int d = 0; d < adj_n; d++) explore(adj_i[d], adj_j[d]);
    } else {
        g_board[i][j] = (char)('0' + cnt);
    }
}

char** updateBoard(char** board, int boardSize, int* boardColSize, int* click, int clickSize, int* returnSize, int** returnColumnSizes) {
    (void)clickSize;
    g_board = board;
    g_m = boardSize;
    g_n = (g_m > 0) ? boardColSize[0] : 0;
    g_visited = (bool*)calloc(g_m * g_n, sizeof(bool));
    explore(click[0], click[1]);
    free(g_visited);
    *returnSize = boardSize;
    *returnColumnSizes = boardColSize;
    return board;
}
