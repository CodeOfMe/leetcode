// 1162. As Far from Land as Possible
#include "common.h"

// 多源 BFS：q 为当前层的格子集合(编码 i*n+j)，逐层向外扩散。
// 与 Python 版本一致：当层为空或已覆盖全部格子(全陆地)时停止，d 即最大距离。
int maxDistance(int** grid, int gridSize, int* gridColSize) {
    int n = gridSize;
    int* q = (int*)malloc(sizeof(int) * n * n);
    int* Q = (int*)malloc(sizeof(int) * n * n);
    int m = 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (grid[i][j]) q[m++] = i * n + j;

    int d = -1;
    int dirs[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    while (m > 0 && m != n * n) {
        int mq = 0;
        for (int c = 0; c < m; c++) {
            int cur = q[c];
            int i = cur / n, j = cur % n;
            for (int k = 0; k < 4; k++) {
                int x = i + dirs[k][0], y = j + dirs[k][1];
                if (x >= 0 && x < n && y >= 0 && y < n && grid[x][y] == 0) {
                    grid[x][y] = 1;
                    Q[mq++] = x * n + y;
                }
            }
        }
        // 下一层作为新的 q
        for (int c = 0; c < mq; c++) q[c] = Q[c];
        m = mq;
        d += 1;
    }
    free(q); free(Q);
    return d;
}
