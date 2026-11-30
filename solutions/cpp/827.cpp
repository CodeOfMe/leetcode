// 827. Making A Large Island
#include "common.h"
class Solution {
public:
    // 先给每个岛屿编号并统计面积（DFS 迭代避免深递归），再对每个水格尝试填成陆地，
    // 合并其相邻的不同岛屿面积 +1，取最大。
    int largestIsland(vector<vector<int>>& grid) {
        int n = grid.size();
        vector<vector<int>> lab(n, vector<int>(n, 0));
        vector<int> cnt(n * n + 2, 0);
        const int dx[4] = {-1, 0, 1, 0};
        const int dy[4] = {0, -1, 0, 1};

        int curr = 0;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 1 && lab[i][j] == 0) {
                    curr++;
                    vector<pair<int, int>> stk{{i, j}};
                    lab[i][j] = curr;
                    while (!stk.empty()) {
                        auto [x, y] = stk.back(); stk.pop_back();
                        cnt[curr]++;
                        for (int d = 0; d < 4; d++) {
                            int nx = x + dx[d], ny = y + dy[d];
                            if (nx >= 0 && nx < n && ny >= 0 && ny < n &&
                                grid[nx][ny] == 1 && lab[nx][ny] == 0) {
                                lab[nx][ny] = curr;
                                stk.push_back({nx, ny});
                            }
                        }
                    }
                }
            }
        }

        int res = 0;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 1) {
                    res = max(res, cnt[lab[i][j]]);
                } else {
                    unordered_set<int> adj;
                    for (int d = 0; d < 4; d++) {
                        int nx = i + dx[d], ny = j + dy[d];
                        if (nx >= 0 && nx < n && ny >= 0 && ny < n && grid[nx][ny] == 1) {
                            adj.insert(lab[nx][ny]);
                        }
                    }
                    int sum = 1;
                    for (int id : adj) sum += cnt[id];
                    res = max(res, sum);
                }
            }
        }
        return res;
    }
};
