// 835. Image Overlap
#include "common.h"

int largestOverlap(int** A, int ASize, int* AColSize, int** B, int BSize, int* BColSize) {
    (void)AColSize; (void)BSize; (void)BColSize;
    int n = ASize;
    int best = 0;
    // 枚举所有平移量 (-n+1 .. n-1)
    for (int v = -n + 1; v <= n - 1; v++)
        for (int h = -n + 1; h <= n - 1; h++) {
            int ov = 0;
            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++) {
                    int r = i + v, c = j + h;
                    if (r >= 0 && r < n && c >= 0 && c < n)
                        ov += A[i][j] && B[r][c];
                }
            if (ov > best) best = ov;
        }
    return best;
}
