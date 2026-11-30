// 463. Island Perimeter
#include "common.h"
class Solution {
public:
    int islandPerimeter(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        vector<vector<bool>> used(m, vector<bool>(n, false));
        int res = 0;
        // DFS：每块陆地先加 4，遇到相邻陆地各减 1 条共享边
        function<void(int, int)> dfs = [&](int i, int j) {
            used[i][j] = true;
            res += 4;
            int dx[4] = {-1, 1, 0, 0}, dy[4] = {0, 0, -1, 1};
            for (int d = 0; d < 4; d++) {
                int x = i + dx[d], y = j + dy[d];
                if (x >= 0 && x < m && y >= 0 && y < n && grid[x][y]) {
                    res -= 1;
                    if (!used[x][y]) dfs(x, y);
                }
            }
        };
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                if (grid[i][j] == 1 && !used[i][j]) dfs(i, j);
        return res;
    }
};
