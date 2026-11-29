// 861. Score After Flipping Matrix
#include "common.h"

// 计算矩阵 A 的最大可能分数：先把首列翻成全 1，再逐列取多数
int matrixScore(int** A, int ASize, int* AColSize) {
    // 根据第一列翻转行，使首列全为 1 以优化初始分数
    for (int i = 0; i < ASize; i++) {
        if (!A[i][0]) {
            for (int c = 0; c < AColSize[0]; c++) A[i][c] = 1 - A[i][c];
        }
    }
    int m = ASize, n = AColSize[0], sm = 0;
    // 计算每一列的最优值（取 1 的个数与 0 的个数的较大者）并累加
    for (int c = 0; c < n; c++) {
        int cnt = 0;
        for (int r = 0; r < m; r++) cnt += A[r][c];
        int best = cnt > (m - cnt) ? cnt : (m - cnt);
        int pow = 1;
        for (int k = 0; k < n - c - 1; k++) pow *= 2; // 2^(n-c-1)
        sm += best * pow;
    }
    return sm;
}
