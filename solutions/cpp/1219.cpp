// 1219. Path with Maximum Gold
#include "common.h"

class Solution {
    int m, n;
    vector<vector<int>> dp, seen;
    vector<vector<int>>* g;

    // dfs：在当前格 (i,j) 累计值为 value 时继续向四方向搜索
    void dfs(int i, int j, int value) {
        seen[i][j] = 1;                      // 标记当前位置已访问
        dp[i][j] = std::max(dp[i][j], value); // 更新当前位置的最大值

        static const int dx[4] = {-1, 1, 0, 0};
        static const int dy[4] = {0, 0, -1, 1};
        for (int t = 0; t < 4; t++) {
            int x = i + dx[t], y = j + dy[t];
            if (0 <= x && x < m && 0 <= y && y < n && (*g)[x][y] > 0 && !seen[x][y]) {
                dfs(x, y, value + (*g)[x][y]);
            }
        }
        seen[i][j] = 0;                      // 回溯：移除当前节点
    }

public:
    int getMaximumGold(vector<vector<int>>& grid) {
        m = grid.size();
        n = grid[0].size();
        g = &grid;
        dp.assign(m, vector<int>(n, 0));
        seen.assign(m, vector<int>(n, 0));

        // 遍历整个网格，寻找起点并进行深度优先搜索
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j]) dfs(i, j, grid[i][j]);
            }
        }

        int res = 0;
        for (auto& row : dp) res = std::max(res, *std::max_element(row.begin(), row.end()));
        return res;
    }
};
