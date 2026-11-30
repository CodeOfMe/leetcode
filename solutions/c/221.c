// 221. Maximal Square
#include "common.h"

// 忠实移植 Python：原算法把 char 单元格原地转成整数并复用，这里用一份 int 工作网格模拟。
int maximalSquare(char** matrix, int matrixSize, int* matrixColSize) {
    if (matrixSize == 0) return 0;
    int rows = matrixSize;
    int cols = matrixColSize[0];
    int* g = (int*)malloc(sizeof(int) * rows * cols);
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            g[i * cols + j] = matrix[i][j] - '0'; // matrix[i][j] = int(matrix[i][j])

    int res = 0, count = 0;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            int idx = i * cols + j;
            if (g[idx] != 0) {
                count = 1;
                // 由左邻更新以本格为右下角的候选宽度
                if (j > 0 && g[idx - 1] != 0) {
                    g[idx] += g[idx - 1];
                }
                // 结合上方一列做扩展
                if (i - 1 >= 0 && g[(i - 1) * cols + j] != 0) {
                    int k = i - 1;
                    int currmin = INT_MAX; // 模拟 curr 列表的 min
                    while (k >= 0 && k >= i - g[idx] + 1 && g[k * cols + j] != 0) {
                        if (g[k * cols + j] >= count + 1) {
                            if (g[k * cols + j] < currmin) currmin = g[k * cols + j];
                            if (currmin >= count + 1) count += 1;
                        } else {
                            break;
                        }
                        k -= 1;
                    }
                }
                int sq = count * count;
                if (sq > res) res = sq; // res = max(res, count**2)
            }
        }
    }
    free(g);
    return res;
}
