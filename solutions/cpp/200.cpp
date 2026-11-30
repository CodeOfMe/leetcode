// 200. Number of Islands
#include "common.h"
class Solution {
public:
    // 计算给定二维网格中岛屿的数量
    int numIslands(vector<vector<char>>& grid) {
        if (grid.empty()) return 0;
        int res = 0, n = (int)grid.size(), m = (int)grid[0].size();
        // 使用深度优先搜索探索岛屿：把访问过的 '1' 标记为 'x'
        function<void(int, int)> explore = [&](int i, int j) {
            grid[i][j] = 'x';
            if (i > 0 && grid[i - 1][j] == '1') explore(i - 1, j);
            if (j > 0 && grid[i][j - 1] == '1') explore(i, j - 1);
            if (i + 1 < n && grid[i + 1][j] == '1') explore(i + 1, j);
            if (j + 1 < m && grid[i][j + 1] == '1') explore(i, j + 1);
        };
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++)
                if (grid[i][j] == '1') { explore(i, j); res += 1; }
        return res;
    }
};
