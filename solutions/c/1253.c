// 1253. Reconstruct a 2-Row Binary Matrix
#include "common.h"

// 贪心构造 2 行矩阵：列和为 2 则两行都填 1；列和为 1 优先填剩余容量较大的一行。
// 中途容量不足或最终 upper/lower 未归零则返回空。
int** reconstructMatrix(int upper, int lower, int* colsum, int colsumSize,
                        int* returnSize, int** returnColumnSizes) {
    int** res = (int**)malloc(sizeof(int*) * 2);
    res[0] = (int*)calloc(colsumSize, sizeof(int));
    res[1] = (int*)calloc(colsumSize, sizeof(int));

    for (int j = 0; j < colsumSize; j++) {
        int sm = colsum[j];
        if (sm == 2) {
            if (upper == 0 || lower == 0) { *returnSize = 0; return res; }
            upper--; lower--;
            res[0][j] = res[1][j] = 1;
        } else if (sm) {
            if (upper == 0 && lower == 0) { *returnSize = 0; return res; }
            if (upper >= lower) { upper--; res[0][j] = 1; }
            else { lower--; res[1][j] = 1; }
        }
    }
    if (upper != 0 || lower != 0) { *returnSize = 0; return res; }

    *returnSize = 2;
    *returnColumnSizes = (int*)malloc(sizeof(int) * 2);
    (*returnColumnSizes)[0] = colsumSize;
    (*returnColumnSizes)[1] = colsumSize;
    return res;
}
