// 598. Range Addition II
#include "common.h"

int maxCount(int m, int n, int** ops, int opsSize, int* opsColSize) {
    (void)opsColSize;
    if (opsSize == 0) {
        // 如果没有操作，返回整个矩阵的大小
        return m * n;
    }
    int min_row = ops[0][0], min_col = ops[0][1]; // 操作中的最小行数和最小列数
    for (int i = 1; i < opsSize; i++) {
        if (ops[i][0] < min_row) min_row = ops[i][0];
        if (ops[i][1] < min_col) min_col = ops[i][1];
    }
    // 最大可能的小矩形个数为：最小行数 * 最小列数
    return min_row * min_col;
}
