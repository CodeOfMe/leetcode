// 546. Remove Boxes
#include "common.h"
class Solution {
public:
    // 忠实移植 Python 的三维记忆化 DP。memo 为 n^3（LeetCode 约束 n<=100）。
    vector<int> A;
    int n;
    vector<vector<vector<int>>> memo;
    vector<vector<vector<char>>> done;

    int dp(int i, int j, int k) {
        if (i > j) return 0;
        if (done[i][j][k]) return memo[i][j][k];
        int i0 = i;                 // 原始 i（memo 以原始 i,j,k 为键）
        int m = i;
        while (m + 1 <= j && A[m + 1] == A[i]) m++;   // 合并 A[i] 的连续段进 k
        i = m;
        k = k + m - i0;
        int ans = dp(i + 1, j, 0) + (k + 1) * (k + 1);
        for (int m2 = i + 1; m2 <= j; m2++) {
            if (A[i] == A[m2])
                ans = std::max(ans, dp(i + 1, m2 - 1, 0) + dp(m2, j, k + 1));
        }
        done[i][j][k] = 1;
        memo[i][j][k] = ans;
        return ans;
    }

    int removeBoxes(vector<int>& boxes) {
        A = boxes;
        n = boxes.size();
        if (n == 0) return 0;
        memo.assign(n, vector<vector<int>>(n, vector<int>(n, 0)));
        done.assign(n, vector<vector<char>>(n, vector<char>(n, 0)));
        return dp(0, n - 1, 0);
    }
};
