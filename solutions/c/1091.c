// 1091. Shortest Path in Binary Matrix
#include "common.h"

// 返回从左上角到右下角的最短路径长度（8 方向），如果无解返回 -1
int shortestPathBinaryMatrix(int** grid, int gridSize, int* gridColSize) {
    int n = gridSize;
    // 起点为障碍物直接返回 -1
    if (grid[0][0] == 1) return -1;
    if (n == 1) return 1; // 起点即终点

    // BFS 队列（存 (i,j) 编码为 i*n+j）
    int* bfs = (int*)malloc(sizeof(int) * n * n);
    int* newq = (int*)malloc(sizeof(int) * n * n);
    int bsz = 0;
    bfs[bsz++] = 0; // (0,0)

    // 已访问集合
    bool* seen = (bool*)calloc(n * n, sizeof(bool));
    seen[0] = true;
    int cnt = 1; // 记录路径长度

    const int dx[8] = {-1, 1, 0, 0, -1, 1, -1, 1};
    const int dy[8] = {0, 0, -1, 1, -1, 1, 1, -1};

    while (bsz > 0) {
        int nsz = 0; // 新的一轮可扩展结点列表
        for (int a = 0; a < bsz; a++) {
            int i = bfs[a] / n, j = bfs[a] % n;
            for (int d = 0; d < 8; d++) {
                int x = i + dx[d], y = j + dy[d];
                // 检查新结点的合法性
                if (x >= 0 && x < n && y >= 0 && y < n && !seen[x * n + y] && grid[x][y] == 0) {
                    // 如果到达终点，返回路径长度
                    if (x == n - 1 && y == n - 1) {
                        free(bfs); free(newq); free(seen);
                        return cnt + 1;
                    }
                    newq[nsz++] = x * n + y;
                    seen[x * n + y] = true; // 记录已访问
                }
            }
        }
        cnt += 1; // 更新步数
        int* tmp = bfs; bfs = newq; newq = tmp; bsz = nsz; // 移动到下一轮
    }

    free(bfs); free(newq); free(seen);
    return -1; // 未找到路径
}
