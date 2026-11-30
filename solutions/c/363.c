// 363. 矩形区域不超过 K 的最大数值和
#include "common.h"

// 列压缩成 1D + 前缀和 + 有序结构(这里用有序数组插入+二分)，忠实还原 Python 的 bisect 思路
int maxSumSubmatrix(int** matrix, int matrixSize, int* matrixColSize, int k) {
    int rows = matrixSize, cols = matrixColSize[0];
    long long INF = (1LL << 60);
    long long mxTotal = -INF;
    long long* dp = (long long*)malloc(sizeof(long long) * rows);
    long long* sums = (long long*)malloc(sizeof(long long) * (rows + 1));
    for (int l = 0; l < cols; l++) {
        for (int i = 0; i < rows; i++) dp[i] = 0;
        for (int r = l; r < cols; r++) {
            for (int i = 0; i < rows; i++) dp[i] += matrix[i][r];
            // sums 为已排序的前缀和数组；Python 用 +inf 作哨兵，这里二分找不到时按 -inf 处理
            int len = 0;
            long long cur = 0, mx = -INF;
            for (int i = 0; i < rows; i++) {
                int p = len;
                while (p > 0 && sums[p - 1] > cur) { sums[p] = sums[p - 1]; p--; }
                sums[p] = cur; len++;
                cur += dp[i];
                long long target = cur - k;
                int lo = 0, hi = len;
                while (lo < hi) { int m = (lo + hi) / 2; if (sums[m] < target) lo = m + 1; else hi = m; }
                long long cand = (lo < len) ? (cur - sums[lo]) : -INF;
                if (cand > mx) mx = cand;
            }
            if (mx > mxTotal) mxTotal = mx;
        }
    }
    free(dp); free(sums);
    return (int)mxTotal;
}
