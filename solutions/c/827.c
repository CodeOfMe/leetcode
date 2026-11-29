// 827. Making A Large Island
#include "common.h"

// 先给每个岛屿编号并统计面积（DFS），再对每个水格尝试填成陆地，
// 合并其相邻的不同岛屿面积 +1，取最大。

static int g_n;
static int lab[50][50];   // 岛屿编号，0 表示未访问/水
static int cnt[2501];     // 各编号面积

static void explore(int** grid, int i, int j, int curr) {
    lab[i][j] = curr;
    cnt[curr]++;
    if (i > 0 && grid[i - 1][j] == 1 && lab[i - 1][j] == 0) explore(grid, i - 1, j, curr);
    if (j > 0 && grid[i][j - 1] == 1 && lab[i][j - 1] == 0) explore(grid, i, j - 1, curr);
    if (i + 1 < g_n && grid[i + 1][j] == 1 && lab[i + 1][j] == 0) explore(grid, i + 1, j, curr);
    if (j + 1 < g_n && grid[i][j + 1] == 1 && lab[i][j + 1] == 0) explore(grid, i, j + 1, curr);
}

int largestIsland(int** grid, int gridSize, int* gridColSize) {
    g_n = gridSize;
    (void)gridColSize;
    for (int i = 0; i < 50; i++) for (int j = 0; j < 50; j++) lab[i][j] = 0;
    for (int i = 0; i < 2501; i++) cnt[i] = 0;

    int curr = 0;
    for (int i = 0; i < g_n; i++) {
        for (int j = 0; j < g_n; j++) {
            if (grid[i][j] == 1 && lab[i][j] == 0) {
                curr++;
                explore(grid, i, j, curr);
            }
        }
    }

    int res = 0;
    for (int i = 0; i < g_n; i++) {
        for (int j = 0; j < g_n; j++) {
            if (grid[i][j] == 1) {
                if (cnt[lab[i][j]] > res) res = cnt[lab[i][j]];
            } else {
                // 收集相邻的不同岛屿编号
                int adj[4];
                int na = 0;
                int cand[4];
                int nc = 0;
                if (i > 0 && grid[i - 1][j] == 1) cand[nc++] = lab[i - 1][j];
                if (j > 0 && grid[i][j - 1] == 1) cand[nc++] = lab[i][j - 1];
                if (i + 1 < g_n && grid[i + 1][j] == 1) cand[nc++] = lab[i + 1][j];
                if (j + 1 < g_n && grid[i][j + 1] == 1) cand[nc++] = lab[i][j + 1];
                for (int k = 0; k < nc; k++) {
                    bool dup = false;
                    for (int m = 0; m < na; m++) if (adj[m] == cand[k]) { dup = true; break; }
                    if (!dup) adj[na++] = cand[k];
                }
                int sum = 1;
                for (int m = 0; m < na; m++) sum += cnt[adj[m]];
                if (sum > res) res = sum;
            }
        }
    }
    return res;
}
