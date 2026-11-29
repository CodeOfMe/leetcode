// 803. Bricks Falling When Hit
#include "common.h"
class Solution {
public:
    vector<vector<int>>* ggrid;
    int m, n;

    // 把与边界相连的砖块标记为 2，返回标记数量。
    int dfs(int i, int j) {
        if (!(i >= 0 && i < m && j >= 0 && j < n) || (*ggrid)[i][j] != 1) return 0;
        (*ggrid)[i][j] = 2;
        return 1 + dfs(i - 1, j) + dfs(i + 1, j) + dfs(i, j - 1) + dfs(i, j + 1);
    }

    // (i,j) 是否与顶行或已固定砖块相邻。
    bool is_connected(int i, int j) {
        if (i == 0) return true;
        static const int dx[4] = {-1, 1, 0, 0};
        static const int dy[4] = {0, 0, -1, 1};
        for (int k = 0; k < 4; k++) {
            int x = i + dx[k], y = j + dy[k];
            if (x >= 0 && x < m && y >= 0 && y < n && (*ggrid)[x][y] == 2) return true;
        }
        return false;
    }

    vector<int> hitBricks(vector<vector<int>>& grid, vector<vector<int>>& hits) {
        ggrid = &grid;
        m = grid.size(); n = grid[0].size();
        vector<int> ret(hits.size(), 0);
        // 先把所有被击中的格子减 1
        for (auto& h : hits) grid[h[0]][h[1]] -= 1;
        // 在最终网格上标记与顶行相连的砖块
        for (int i = 0; i < n; i++) dfs(0, i);
        // 逆序加回每块砖，统计新固定住的砖块数
        for (int k = (int)hits.size() - 1; k >= 0; k--) {
            int i = hits[k][0], j = hits[k][1];
            grid[i][j] += 1;
            if (grid[i][j] && is_connected(i, j)) {
                ret[k] = dfs(i, j) - 1;
            }
        }
        return ret;
    }
};
