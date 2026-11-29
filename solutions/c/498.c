// 498. Diagonal Traverse
#include "common.h"

// 双指针模拟对角线遍历，方向 d=1 向右上、d=-1 向左下，到达边界转折。
// 条件运算符优先级（&& 高于 ||）与 Python 一致，直接照搬。
int* findDiagonalOrder(int** mat, int matSize, int* matColSize, int* returnSize) {
    int n = matSize;
    int m = n ? matColSize[0] : 0;
    int total = n * m;
    int* res = (int*)malloc(sizeof(int) * (total > 0 ? total : 1));
    int cnt = 0;
    int i = 0, j = 0, d = 1;
    while (i < n && j < m) {
        res[cnt++] = mat[i][j];
        if ((j + 1 < m && (i == 0 && d == 1)) || (i == n - 1 && d == -1)) {
            j += 1; d = -d;
        } else if ((i + 1 < n && (j == 0 && d == -1)) || (j == m - 1 && d == 1)) {
            i += 1; d = -d;
        } else if (d == 1) {
            i -= 1; j += 1;
        } else {
            i += 1; j -= 1;
        }
    }
    *returnSize = cnt;
    return res;
}
