// 934. Shortest Bridge
#include "common.h"

class Solution {
public:
    int n, step;
    vector<pair<int,int>> q;
    vector<vector<int>>* A;

    void dfs(int i, int j) {
        // 第一个岛屿整片标 -1 并入队，用于多源 BFS
        (*A)[i][j] = -1;
        q.push_back({i, j});
        static const int dx[4] = {-1, 1, 0, 0};
        static const int dy[4] = {0, 0, -1, 1};
        for (int k = 0; k < 4; k++) {
            int x = i + dx[k], y = j + dy[k];
            if (x >= 0 && x < n && y >= 0 && y < n && (*A)[x][y] == 1) dfs(x, y);
        }
    }

    int shortestBridge(vector<vector<int>>& grid) {
        A = &grid; n = (int)grid.size();
        bool found = false;
        for (int i = 0; i < n && !found; i++)
            for (int j = 0; j < n && !found; j++)
                if (grid[i][j]) { dfs(i, j); found = true; }
        step = 0;
        static const int dx[4] = {-1, 1, 0, 0};
        static const int dy[4] = {0, 0, -1, 1};
        while (true) {
            vector<pair<int,int>> nw;
            for (auto& [i, j] : q) {
                for (int k = 0; k < 4; k++) {
                    int x = i + dx[k], y = j + dy[k];
                    if (x >= 0 && x < n && y >= 0 && y < n) {
                        if ((*A)[x][y] == 1) return step;
                        else if ((*A)[x][y] == 0) {
                            (*A)[x][y] = -1;
                            nw.push_back({x, y});
                        }
                    }
                }
            }
            step++;
            q = nw;
        }
    }
};
