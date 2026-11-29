// 980. Unique Paths III
#include "common.h"
class Solution {
public:
    int m, n, visit, walks;

    // 深度优先搜索，参数为当前坐标 (i, j) 和已访问过的非障碍格子数量 visited
    void dfs(vector<vector<int>>& grid, int i, int j, int visited) {
        if (grid[i][j] == 2) {
            // 到达终点，检查是否所有非障碍格子都被访问过
            walks += (visited == visit);
            return;
        }
        const int dx[4] = {-1, 1, 0, 0};
        const int dy[4] = {0, 0, -1, 1};
        for (int d = 0; d < 4; d++) {
            int x = i + dx[d], y = j + dy[d];
            // 检查边界和障碍物
            if (x >= 0 && x < m && y >= 0 && y < n && grid[x][y] != -1) {
                grid[i][j] -= 1;  // 标记当前位置为已访问，防止重复访问
                dfs(grid, x, y, visited + 1);
                grid[i][j] += 1;  // 还原现场
            }
        }
    }

    int uniquePathsIII(vector<vector<int>>& grid) {
        m = (int)grid.size();
        n = (int)grid[0].size();
        int obstacles = 0;
        for (auto& row : grid)
            for (int c : row)
                if (c == -1) obstacles++;
        visit = m * n - obstacles;  // 需要访问的非障碍格子数量
        walks = 0;

        // 遍历整个网格，寻找起点并进行深度优先搜索
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                if (grid[i][j] == 1) {
                    grid[i][j] -= 1;  // 标记起点为已访问
                    dfs(grid, i, j, 1);
                }
        return walks;
    }
};
