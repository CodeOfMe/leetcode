// 885. Spiral Matrix III
#include "common.h"

int** spiralMatrixIII(int R, int C, int r0, int c0, int* returnSize, int** returnColumnSizes) {
    // 方向：上、右、下、左
    int direct[4][2] = {{-1, 0}, {0, 1}, {1, 0}, {0, -1}};
    int n = R * C;
    int **res = (int**)malloc(sizeof(int*) * n);
    for (int i = 0; i < n; i++) res[i] = NULL;

    int cnt = 0;
    // 起点先放入结果
    res[cnt] = (int*)malloc(sizeof(int) * 2);
    res[cnt][0] = r0; res[cnt][1] = c0; cnt++;

    int l = 1, ind = 1; // 步长与方向索引
    while (cnt < n) {
        for (int t = 0; t < 2; t++) { // 每层走两个方向
            for (int s = 0; s < l; s++) {
                r0 += direct[ind][0];
                c0 += direct[ind][1];
                if (0 <= r0 && r0 < R && 0 <= c0 && c0 < C) {
                    res[cnt] = (int*)malloc(sizeof(int) * 2);
                    res[cnt][0] = r0; res[cnt][1] = c0; cnt++;
                }
            }
            ind = (ind + 1) % 4; // 更换方向
        }
        l += 1; // 步长增加
    }

    *returnSize = n;
    int *cols = (int*)malloc(sizeof(int) * n);
    for (int i = 0; i < n; i++) cols[i] = 2;
    *returnColumnSizes = cols;
    return res;
}
