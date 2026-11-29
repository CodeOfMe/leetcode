// 892. Surface Area of 3D Shapes
#include "common.h"
class Solution {
public:
    int surfaceArea(vector<vector<int>>& grid) {
        int n = grid.size(); long long sm = 0;
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++) {
                int h = grid[i][j];
                if (h) sm += h * 4 + 2;                 // 上下顶底 + 四个侧面
                if (i > 0)     sm -= min(grid[i - 1][j], h);
                if (j > 0)     sm -= min(grid[i][j - 1], h);
                if (i < n - 1) sm -= min(grid[i + 1][j], h);
                if (j < n - 1) sm -= min(grid[i][j + 1], h);
            }
        return (int)sm;
    }
};
