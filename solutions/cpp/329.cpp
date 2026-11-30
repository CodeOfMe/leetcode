// 329. 矩阵中的最长递增路径
#include "common.h"
class Solution {
    vector<vector<int>> dp;
    int m, n;

    // 深度优先搜索：计算从 (i,j) 出发的最长递增路径长度
    int dfs(int i, int j, vector<vector<int>>& matrix) {
        if (dp[i][j] == 0) {
            int best = 1;
            const int dx[4] = {-1, 1, 0, 0};
            const int dy[4] = {0, 0, -1, 1};
            for (int k = 0; k < 4; k++) {
                int x = i + dx[k], y = j + dy[k];
                if (x >= 0 && x < m && y >= 0 && y < n && matrix[x][y] > matrix[i][j]) {
                    best = max(best, 1 + dfs(x, y, matrix));
                }
            }
            dp[i][j] = best;
        }
        return dp[i][j];
    }

public:
    int longestIncreasingPath(vector<vector<int>>& matrix) {
        if (matrix.empty()) return 0;
        m = matrix.size();
        n = matrix[0].size();
        // dp 数组，记录每个位置的最长递增路径长度，0 表示未计算
        dp.assign(m, vector<int>(n, 0));

        int res = 0;
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                res = max(res, dfs(i, j, matrix));
        return res;
    }
};
