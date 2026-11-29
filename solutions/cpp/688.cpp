// 688. Knight Probability in Chessboard
#include "common.h"
class Solution {
public:
    int N, K;
    vector<vector<vector<double>>> memo;

    // 概率 p 由层数唯一决定（每层除以 8），可用 (i,j,k) 作记忆键
    double dfs(int i, int j, double p, int k) {
        if (i >= 0 && i < N && j >= 0 && j < N && k < K) {
            double sm = 0;
            const int dx[8] = {-1, -2, -2, -1, 1, 2, 2, 1};
            const int dy[8] = {-2, -1, 1, 2, 2, 1, -1, -2};
            for (int d = 0; d < 8; d++) {
                int ni = i + dx[d], nj = j + dy[d];
                bool inb = (ni >= 0 && ni < N && nj >= 0 && nj < N);
                if (inb && memo[ni][nj][k] >= 0) {
                    sm += memo[ni][nj][k];
                } else {
                    double val = dfs(ni, nj, p / 8, k + 1);
                    if (inb) memo[ni][nj][k] = val;
                    sm += val;
                }
            }
            return sm;
        }
        return (i >= 0 && i < N && j >= 0 && j < N) ? p : 0.0;
    }

    double knightProbability(int n, int k, int r, int c) {
        N = n; K = k;
        memo.assign(N, vector<vector<double>>(N, vector<double>(K + 1, -1.0)));
        return dfs(r, c, 1.0, 0);
    }
};
