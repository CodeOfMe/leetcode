// 695. Max Area of Island
#include "common.h"

static int gM, gN;

// 递归探索陆地并置 0 标记已访问，返回当前岛屿面积
static int explore(int** grid, int i, int j) {
    grid[i][j] = 0;
    int area = 1;
    const int dx[4] = {-1, 1, 0, 0};
    const int dy[4] = {0, 0, -1, 1};
    for (int d = 0; d < 4; d++) {
        int x = i + dx[d], y = j + dy[d];
        if (x >= 0 && x < gM && y >= 0 && y < gN && grid[x][y])
            area += explore(grid, x, y);
    }
    return area;
}

int maxAreaOfIsland(int** grid, int gridSize, int* gridColSize) {
    gM = gridSize;
    gN = gridSize > 0 ? gridColSize[0] : 0;
    int best = 0;
    for (int i = 0; i < gM; i++)
        for (int j = 0; j < gN; j++)
            if (grid[i][j]) {
                int a = explore(grid, i, j);
                if (a > best) best = a;
            }
    return best;
}
