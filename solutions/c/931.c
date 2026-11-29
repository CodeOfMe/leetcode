// 931. Minimum Falling Path Sum
#include "common.h"

// 自第二行起，每个元素累加上一行相邻三格的最小值，最后取末行最小
int minFallingPathSum(int** A, int ASize, int* AColSize) {
    (void)AColSize;
    int n = ASize;
    for (int i = 1; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int lo = j - 1 < 0 ? 0 : j - 1;     // max(0, j-1)
            int mn = A[i - 1][j];               // 区间 [lo, j+2) 的最小值
            for (int k = lo; k <= j + 1 && k < n; k++)
                if (A[i - 1][k] < mn) mn = A[i - 1][k];
            A[i][j] += mn;
        }
    }
    int res = A[n - 1][0];
    for (int j = 1; j < n; j++) if (A[n - 1][j] < res) res = A[n - 1][j];
    return res;
}
