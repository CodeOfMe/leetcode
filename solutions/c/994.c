// 994. Rotting Oranges
#include "common.h"

// 多源 BFS 模拟腐烂传播：每轮把与腐烂橘子相邻的新鲜橘子感染，时间 +1。
int orangesRotting(int** grid, int gridSize, int* gridColSize) {
    int m = gridSize, n = gridColSize ? gridColSize[0] : 0;
    int* qi = (int*)malloc(sizeof(int) * m * n);
    int* qj = (int*)malloc(sizeof(int) * m * n);
    int head = 0, tail = 0;
    // 初始化所有腐烂橘子入队
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
            if (grid[i][j] == 2) { qi[tail] = i; qj[tail] = j; tail++; }

    int t = 0;
    int dirs[4][2] = {{-1,0},{1,0},{0,-1},{0,1}};
    while (head < tail) {
        int sz = tail - head; // 当前轮次的腐烂橘子
        int cnt = 0;
        for (int c = 0; c < sz; c++) {
            int i = qi[head], j = qj[head]; head++;
            for (int d = 0; d < 4; d++) {
                int x = i + dirs[d][0], y = j + dirs[d][1];
                if (x >= 0 && x < m && y >= 0 && y < n && grid[x][y] == 1) {
                    grid[x][y] = 2;
                    qi[tail] = x; qj[tail] = y; tail++;
                    cnt++;
                }
            }
        }
        if (cnt) t++;
    }

    // 检查是否还有新鲜橘子
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
            if (grid[i][j] == 1) { free(qi); free(qj); return -1; }
    free(qi); free(qj);
    return t;
}
