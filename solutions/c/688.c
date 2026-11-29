// 688. Knight Probability in Chessboard
#include "common.h"

// 记忆化递归：memo[i][j][k] 表示位于 (i,j)、剩余步数进度为 k 时留在棋盘上的概率
// 概率 p 由层数唯一决定（每层除以 8），所以可以用 (i,j,k) 作为记忆键，与 Python 一致
static int gN, gK;
static double* memo; // 大小 N*N*(K+1)，-1 表示未计算

static double dfs(int i, int j, double p, int k) {
    if (i >= 0 && i < gN && j >= 0 && j < gN && k < gK) {
        double sm = 0;
        const int dx[8] = {-1, -2, -2, -1, 1, 2, 2, 1};
        const int dy[8] = {-2, -1, 1, 2, 2, 1, -1, -2};
        for (int d = 0; d < 8; d++) {
            int ni = i + dx[d], nj = j + dy[d];
            double val;
            int inb = (ni >= 0 && ni < gN && nj >= 0 && nj < gN);
            int idx = inb ? ((ni * gN + nj) * (gK + 1) + k) : -1;
            if (inb && memo[idx] >= 0) {
                val = memo[idx];
            } else {
                val = dfs(ni, nj, p / 8, k + 1);
                if (inb) memo[idx] = val;
            }
            sm += val;
        }
        return sm;
    } else {
        // 越界返回 0，步数用尽且仍在棋盘内返回当前概率 p
        return (i >= 0 && i < gN && j >= 0 && j < gN) ? p : 0.0;
    }
}

double knightProbability(int N, int K, int r, int c) {
    gN = N; gK = K;
    memo = (double*)malloc(sizeof(double) * (size_t)N * N * (K + 1));
    for (size_t t = 0; t < (size_t)N * N * (K + 1); t++) memo[t] = -1.0;
    double ans = dfs(r, c, 1.0, 0);
    free(memo);
    return ans;
}
