// 417. Pacific Atlantic Water Flow
#include "common.h"

class Solution {
public:
    // 从太平洋/大西洋边界出发做 DFS：水能从某格流向海洋，当且仅当存在一条非递减路径通向边界。
    // pac/atl 分别记录能流入太平洋/大西洋的格子，交集即为答案。
    vector<vector<int>> pacificAtlantic(vector<vector<int>>& heights) {
        int m = (int)heights.size();
        if (m == 0 || heights[0].empty()) return {};
        int n = (int)heights[0].size();

        vector<vector<bool>> pac(m, vector<bool>(n, false));
        vector<vector<bool>> atl(m, vector<bool>(n, false));

        function<void(int, int, vector<vector<bool>>&)> explore =
            [&](int i, int j, vector<vector<bool>>& ocean) {
                ocean[i][j] = true;
                if (i > 0 && !ocean[i - 1][j] && heights[i - 1][j] >= heights[i][j])
                    explore(i - 1, j, ocean);
                if (i + 1 < m && !ocean[i + 1][j] && heights[i + 1][j] >= heights[i][j])
                    explore(i + 1, j, ocean);
                if (j > 0 && !ocean[i][j - 1] && heights[i][j - 1] >= heights[i][j])
                    explore(i, j - 1, ocean);
                if (j + 1 < n && !ocean[i][j + 1] && heights[i][j + 1] >= heights[i][j])
                    explore(i, j + 1, ocean);
            };

        // 从边界出发标记可达海洋的格子
        for (int i = 0; i < m; i++) {
            if (!pac[i][0]) explore(i, 0, pac);            // 左边界（太平洋）
            if (!atl[m - 1][i]) explore(m - 1, i, atl);    // 下边界（大西洋）
        }
        for (int j = 0; j < n; j++) {
            if (!pac[0][j]) explore(0, j, pac);            // 上边界（太平洋）
            if (!atl[j][n - 1]) explore(j, n - 1, atl);    // 右边界（大西洋）
        }

        vector<vector<int>> res;
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                if (pac[i][j] && atl[i][j]) res.push_back({i, j});
        return res;
    }
};
