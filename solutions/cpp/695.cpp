// 695. Max Area of Island
#include "common.h"
class Solution {
public:
    vector<vector<int>>* g;
    int m, n;

    // 递归探索陆地并置 0 标记已访问，返回当前岛屿面积
    int explore(int i, int j) {
        (*g)[i][j] = 0;
        int area = 1;
        const int dx[4] = {-1, 1, 0, 0};
        const int dy[4] = {0, 0, -1, 1};
        for (int d = 0; d < 4; d++) {
            int x = i + dx[d], y = j + dy[d];
            if (x >= 0 && x < m && y >= 0 && y < n && (*g)[x][y])
                area += explore(x, y);
        }
        return area;
    }

    int maxAreaOfIsland(vector<vector<int>>& grid) {
        g = &grid;
        m = grid.size();
        n = m ? grid[0].size() : 0;
        int best = 0;
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                if (grid[i][j])
                    best = max(best, explore(i, j));
        return best;
    }
};
