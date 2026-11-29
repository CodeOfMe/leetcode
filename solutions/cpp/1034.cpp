// 1034. Coloring A Border
#include "common.h"
class Solution {
    int m, n, tar;
    vector<vector<int>>* mat;   // 原始网格（不修改，判色要用原值）
    vector<vector<int>>* out;   // 拷贝出的结果，边界先标 0
    vector<vector<bool>> seen;

    void dfs(int i, int j) {
        seen[i][j] = true;      // 记录已访问的单元格

        // 非内部点，或四邻颜色不全等于目标颜色，则为边界，先标 0 占位
        if (!(i > 0 && i < m - 1 && j > 0 && j < n - 1 &&
              (*mat)[i - 1][j] == tar && (*mat)[i + 1][j] == tar &&
              (*mat)[i][j - 1] == tar && (*mat)[i][j + 1] == tar)) {
            (*out)[i][j] = 0;
        }

        static const int dirs[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
        for (int k = 0; k < 4; k++) {
            int x = i + dirs[k][0], y = j + dirs[k][1];
            if (x >= 0 && x < m && y >= 0 && y < n &&
                (*mat)[x][y] == tar && !seen[x][y]) {
                dfs(x, y);
            }
        }
    }

public:
    vector<vector<int>> colorBorder(vector<vector<int>>& grid, int r0, int c0, int color) {
        m = (int)grid.size();
        n = (int)grid[0].size();
        tar = grid[r0][c0];     // 目标颜色
        mat = &grid;
        out = new vector<vector<int>>(grid);  // 深拷贝原始网格用于着色
        seen.assign(m, vector<bool>(n, false));

        dfs(r0, c0);            // 从起始点进行深度优先搜索

        // 遍历更新后的矩阵，对边界单元格进行颜色填充
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                if ((*out)[i][j] == 0) (*out)[i][j] = color;

        vector<vector<int>> res = std::move(*out);
        delete out;
        return res;
    }
};
