// 1260. Shift 2D Grid
#include "common.h"
class Solution {
public:
    // 展平成一维，整体右移 k（取模），再按列宽重组
    vector<vector<int>> shiftGrid(vector<vector<int>>& grid, int k) {
        int m = grid.size(), n = grid[0].size(), total = m * n;
        k %= total;
        vector<int> chain(total);
        for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) chain[i * n + j] = grid[i][j];
        vector<int> shifted(total);
        for (int idx = 0; idx < total; idx++) shifted[idx] = chain[(idx - k + total) % total];
        vector<vector<int>> res(m, vector<int>(n));
        for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) res[i][j] = shifted[i * n + j];
        return res;
    }
};
