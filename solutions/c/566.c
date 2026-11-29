// 566. Reshape the Matrix
#include "common.h"

// 展平后按 r*c 重组；若元素总数不符则返回原矩阵
int** matrixReshape(int** nums, int numsSize, int* numsColSize, int r, int c, int* returnSize, int** returnColumnSizes) {
    int m = numsSize, n = numsColSize[0];
    // 元素总数不符，返回原矩阵
    if (r * c != m * n) {
        *returnSize = m;
        *returnColumnSizes = (int*)malloc(sizeof(int) * m);
        for (int i = 0; i < m; i++) (*returnColumnSizes)[i] = n;
        return nums;
    }
    // 展平为一维
    int* flat = (int*)malloc(sizeof(int) * (m * n));
    int pos = 0;
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
            flat[pos++] = nums[i][j];
    // 按要求分割重组为 r 行 c 列
    int** out = (int**)malloc(sizeof(int*) * r);
    int* colSizes = (int*)malloc(sizeof(int) * r);
    for (int i = 0; i < r; i++) {
        out[i] = (int*)malloc(sizeof(int) * c);
        for (int j = 0; j < c; j++) out[i][j] = flat[c * i + j];
        colSizes[i] = c;
    }
    free(flat);
    *returnSize = r;
    *returnColumnSizes = colSizes;
    return out;
}
