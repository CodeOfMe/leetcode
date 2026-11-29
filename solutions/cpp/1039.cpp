// 1039. Minimum Score Triangulation of Polygon
#include "common.h"

class Solution {
    // 区间 DP 自顶向下 + memo，对应 Python 的 memo 字典
    vector<vector<int>> memo;
    vector<int>* Ap;

    int dp(int i, int j) {
        if (memo[i][j] != -1) return memo[i][j];
        int best = INT_MAX;
        vector<int>& A = *Ap;
        for (int k = i + 1; k < j; k++) {
            best = min(best, dp(i, k) + dp(k, j) + A[i] * A[j] * A[k]);
        }
        if (best == INT_MAX) best = 0; // 无可分割点时为 0
        return memo[i][j] = best;
    }
public:
    int minScoreTriangulation(vector<int>& A) {
        int n = A.size();
        Ap = &A;
        memo.assign(n, vector<int>(n, -1));
        return dp(0, n - 1);
    }
};
