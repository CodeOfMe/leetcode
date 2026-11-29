// 119. Pascal's Triangle II
#include "common.h"

// 返回杨辉三角的第 rowIndex 行（滚动一维数组迭代）
int* getRow(int rowIndex, int* returnSize) {
    int n = rowIndex + 1;
    int* row = (int*)malloc(sizeof(int) * n);
    row[0] = 1;                          // 初始行 [1]
    *returnSize = n;
    // 自上一层滚动生成到第 rowIndex 层
    for (int r = 1; r <= rowIndex; r++) {
        // 从右往左更新，避免覆盖；新行长度 r+1，两端为 1
        row[r] = 1;
        for (int i = r - 1; i >= 1; i--)
            row[i] = row[i - 1] + row[i];
        row[0] = 1;
    }
    return row;
}
