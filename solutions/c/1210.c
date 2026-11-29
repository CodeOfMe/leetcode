// 1210. Minimum Moves to Reach Target with Rotations
#include "common.h"

// 状态 (i, j, hv)：蛇头在 (i,j)。hv=0 水平（占 (i,j-1),(i,j)），hv=1 竖直（占 (i-1,j),(i,j)）
// BFS 逐层扩展，记录已访问状态
static int key(int i, int j, int hv, int n) { return (i * n + j) * 2 + hv; }

int minimumMoves(int** grid, int gridSize, int* gridColSize) {
    (void)gridColSize;
    int n = gridSize;
    bool* seen = (bool*)calloc(n * n * 2, sizeof(bool));
    // 当前层与下一层状态列表
    int* q = (int*)malloc(sizeof(int) * n * n * 2);
    int* nw = (int*)malloc(sizeof(int) * n * n * 2);
    int qn = 0;
    q[qn++] = key(0, 1, 0, n); // 初始：水平，头在 (0,1)
    seen[key(0, 1, 0, n)] = true;
    int move = 0;

    while (qn > 0) {
        int wn = 0;
        for (int t = 0; t < qn; t++) {
            int code = q[t];
            int hv = code & 1;
            int ij = code >> 1;
            int i = ij / n, j = ij % n;

            // 到达终点且水平
            if (i == n - 1 && j == n - 1 && !hv) { free(q); free(nw); free(seen); return move; }

            if (hv) {
                // 竖直：向下平移
                if (i < n - 1 && grid[i + 1][j] == 0) {
                    int k = key(i + 1, j, 1, n);
                    if (!seen[k]) { seen[k] = true; nw[wn++] = k; }
                }
                // 竖直：向右平移 + 旋转成水平
                if (j + 1 < n && grid[i][j + 1] == 0 && grid[i - 1][j + 1] == 0) {
                    int k1 = key(i, j + 1, 1, n);
                    if (!seen[k1]) { seen[k1] = true; nw[wn++] = k1; }
                    int k0 = key(i - 1, j + 1, 0, n);
                    if (!seen[k0]) { seen[k0] = true; nw[wn++] = k0; }
                }
            } else {
                // 水平：向右平移
                if (j + 1 < n && grid[i][j + 1] == 0) {
                    int k = key(i, j + 1, 0, n);
                    if (!seen[k]) { seen[k] = true; nw[wn++] = k; }
                }
                // 水平：向下平移 + 旋转成竖直
                if (i + 1 < n && grid[i + 1][j] == 0 && grid[i + 1][j - 1] == 0) {
                    int k0 = key(i + 1, j, 0, n);
                    if (!seen[k0]) { seen[k0] = true; nw[wn++] = k0; }
                    int k1 = key(i + 1, j - 1, 1, n);
                    if (!seen[k1]) { seen[k1] = true; nw[wn++] = k1; }
                }
            }
        }
        int* tmp = q; q = nw; nw = tmp;
        qn = wn;
        move++;
    }
    free(q); free(nw); free(seen);
    return -1;
}
