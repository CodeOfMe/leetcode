// 807. Max Increase to Keep City Skyline
#include "common.h"
class Solution {
public:
    // 每行最大 mx_i、每列最大 mx_j；每个格子最多提升到 min(mx_i,mx_j)，累计增量。
    int maxIncreaseKeepingSkyline(vector<vector<int>>& grid) {
        int n = grid.size(), m = grid[0].size();
        vector<int> mx_i(n), mx_j(m);
        for (int i = 0; i < n; i++)
            mx_i[i] = *max_element(grid[i].begin(), grid[i].end());
        fill(mx_j.begin(), mx_j.end(), INT_MIN);
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++)
                mx_j[j] = max(mx_j[j], grid[i][j]);
        int res = 0;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                int prev = grid[i][j];
                grid[i][j] = min(mx_i[i], mx_j[j]);
                res += grid[i][j] - prev;
            }
        }
        return res;
    }
};
