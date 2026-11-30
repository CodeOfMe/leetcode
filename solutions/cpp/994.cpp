// 994. Rotting Oranges
#include "common.h"
class Solution {
public:
    int orangesRotting(vector<vector<int>>& grid) {
        // 多源 BFS 模拟腐烂传播，每轮把相邻新鲜橘子感染，时间 +1。
        int m = grid.size(), n = grid[0].size();
        queue<pair<int,int>> bfs;
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                if (grid[i][j] == 2) bfs.push({i, j});

        int t = 0;
        int dirs[4][2] = {{-1,0},{1,0},{0,-1},{0,1}};
        while (!bfs.empty()) {
            int sz = bfs.size(), cnt = 0;
            for (int c = 0; c < sz; c++) {
                auto [i, j] = bfs.front(); bfs.pop();
                for (auto& d : dirs) {
                    int x = i + d[0], y = j + d[1];
                    if (x >= 0 && x < m && y >= 0 && y < n && grid[x][y] == 1) {
                        grid[x][y] = 2;
                        bfs.push({x, y});
                        cnt++;
                    }
                }
            }
            if (cnt) t++;
        }

        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                if (grid[i][j] == 1) return -1;
        return t;
    }
};
