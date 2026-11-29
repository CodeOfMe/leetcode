// 741. Cherry Pickup
#include "common.h"
class Solution {
public:
    int cherryPickup(vector<vector<int>>& grid) {
        // 右下角为 -1 直接返回 0
        int n = grid.size();
        if (grid[n - 1][n - 1] == -1) return 0;
        // 四维记忆化 dp(i1,j1,i2,j2)
        vector<vector<vector<vector<int>>>> memo(n,
            vector<vector<vector<int>>>(n,
                vector<vector<int>>(n, vector<int>(n, INT_MIN))));
        function<int(int,int,int,int)> dp = [&](int i1, int j1, int i2, int j2) -> int {
            // 越界或遇到 -1
            if (i1 == n || j1 == n || i2 == n || j2 == n) return -1;
            if (grid[i1][j1] == -1 || grid[i2][j2] == -1) return -1;
            int &m = memo[i1][j1][i2][j2];
            if (m != INT_MIN) return m;
            // 同时到达终点
            if (i1 == n - 1 && i2 == n - 1 && j1 == n - 1 && j2 == n - 1)
                return grid[n - 1][n - 1];
            // 四种移动取最大
            int mx = max({dp(i1 + 1, j1, i2 + 1, j2), dp(i1 + 1, j1, i2, j2 + 1),
                          dp(i1, j1 + 1, i2 + 1, j2), dp(i1, j1 + 1, i2, j2 + 1)});
            int out;
            if (mx == -1) out = -1;
            else if (i1 == i2 && j1 == j2) out = mx + grid[i1][j1];   // 同格只算一次
            else out = mx + grid[i1][j1] + grid[i2][j2];
            return m = out;
        };
        return max(0, dp(0, 0, 0, 0));
    }
};
