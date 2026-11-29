// 840. Magic Squares In Grid
#include "common.h"

static int rowsum(int** g, int r, int c) { return g[r][c] + g[r][c + 1] + g[r][c + 2]; }
static int colsum(int** g, int r, int c) { return g[r][c] + g[r + 1][c] + g[r + 2][c]; }

int numMagicSquaresInside(int** grid, int gridSize, int* gridColSize) {
    (void)gridColSize;
    int res = 0;
    for (int i = 0; i + 2 < gridSize; i++)
        for (int j = 0; j + 2 < grid[0]; j++) {
            int s0 = rowsum(grid, i, j);
            int s1 = rowsum(grid, i + 1, j);
            int s2 = rowsum(grid, i + 2, j);
            int c0 = colsum(grid, i, j);
            int c1 = colsum(grid, i, j + 1);
            int c2 = colsum(grid, i, j + 2);
            int d1 = grid[i][j] + grid[i + 1][j + 1] + grid[i + 2][j + 2];
            int d2 = grid[i + 2][j] + grid[i + 1][j + 1] + grid[i][j + 2];
            if (s0 == s1 && s1 == s2 && s2 == c0 && c0 == c1 && c1 == c2 && c2 == d1 && d1 == d2) {
                // 数字必须是 1..9 各出现一次
                int seen[16] = {0}, ok = 1;
                for (int a = 0; a < 3 && ok; a++)
                    for (int b = 0; b < 3 && ok; b++) {
                        int v = grid[i + a][j + b];
                        if (v < 1 || v > 9 || seen[v]) ok = 0;
                        else seen[v] = 1;
                    }
                if (ok) res++;
            }
        }
    return res;
}
