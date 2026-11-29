// 764. Largest Plus Sign
#include "common.h"

// dp[i][j][0..3] 分别是该点向上/左/下/右连续 1 的最大长度。矿点跳过。
// 忠实还原 Python 的四方向 DP 思路。
static bool is_mine(int** mines, int minesSize, int i, int j) {
    for (int k = 0; k < minesSize; k++)
        if (mines[k][0] == i && mines[k][1] == j) return true;
    return false;
}

int orderOfLargestPlusSign(int N, int** mines, int minesSize, int* minesColSize) {
    // dp[N][N][4]
    int (*dp)[4] = (int(*)[4])calloc((size_t)N * N, sizeof(int[4]));
    #define DP(i, j) dp[(i) * N + (j)]

    int res = 0;
    // 上、左方向
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (!is_mine(mines, minesSize, i, j)) {
                DP(i, j)[0] = (i > 0) ? DP(i - 1, j)[0] + 1 : 1;
                DP(i, j)[1] = (j > 0) ? DP(i, j - 1)[1] + 1 : 1;
            }
        }
    }
    // 下、右方向，并更新结果
    for (int i = N - 1; i >= 0; i--) {
        for (int j = N - 1; j >= 0; j--) {
            if (!is_mine(mines, minesSize, i, j)) {
                DP(i, j)[2] = (i + 1 < N) ? DP(i + 1, j)[2] + 1 : 1;
                DP(i, j)[3] = (j + 1 < N) ? DP(i, j + 1)[3] + 1 : 1;
                int m = DP(i, j)[0];
                for (int d = 1; d < 4; d++) if (DP(i, j)[d] < m) m = DP(i, j)[d];
                if (m > res) res = m;
            }
        }
    }
    free(dp);
    return res;
}
