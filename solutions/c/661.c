// 661. Image Smoother
#include "common.h"

// 对每个像素取自身及邻域有效像素的平均值（向下取整）
int** imageSmoother(int** M, int MSize, int* NSize, int* returnSize) {
    int m = MSize, n = *NSize;
    int** grid = (int**)malloc(sizeof(int*) * m);
    for (int i = 0; i < m; i++) grid[i] = (int*)calloc(n, sizeof(int));

    static const int dx[9] = {0, -1, 1, 0, 0, -1, -1, 1, 1};
    static const int dy[9] = {0, 0, 0, -1, 1, -1, 1, 1, -1};

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            int sum = 0, cnt = 0;
            for (int t = 0; t < 9; t++) {
                int ni = i + dx[t], nj = j + dy[t];
                if (0 <= ni && ni < m && 0 <= nj && nj < n) {
                    sum += M[ni][nj];
                    cnt++;
                }
            }
            grid[i][j] = sum / cnt; // C 整除对非负数等价于 Python 的 //
        }
    }
    *returnSize = m;
    return grid;
}
