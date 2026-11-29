// 118. Pascal's Triangle
#include "common.h"

// 生成杨辉三角的前 numRows 行
int** generate(int numRows, int* returnSize, int** returnColumnSizes) {
    if (numRows <= 0) {                  // numRows 非正返回空
        *returnSize = 0;
        *returnColumnSizes = NULL;
        return NULL;
    }
    int** res = (int**)malloc(sizeof(int*) * numRows);
    int* cols = (int*)malloc(sizeof(int) * numRows);
    res[0] = (int*)malloc(sizeof(int));  // 首行 [1]
    res[0][0] = 1;
    cols[0] = 1;
    for (int r = 1; r < numRows; r++) {
        res[r] = (int*)malloc(sizeof(int) * (r + 1));
        res[r][0] = 1;                    // 首元素固定 1
        res[r][r] = 1;                    // 末元素固定 1
        // 中间元素为上一行相邻两元素之和
        for (int i = 1; i < r; i++)
            res[r][i] = res[r - 1][i - 1] + res[r - 1][i];
        cols[r] = r + 1;
    }
    *returnSize = numRows;
    *returnColumnSizes = cols;
    return res;
}
