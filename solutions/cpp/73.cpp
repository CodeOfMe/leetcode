// 73. Set Matrix Zeroes
#include "common.h"
class Solution {
public:
    void setZeroes(vector<vector<int>>& matrix) {
        // 记录含 0 的行与列，再统一置零
        int m = matrix.size(), n = matrix[0].size();
        vector<bool> zr(m, false), zc(n, false);
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                if (matrix[i][j] == 0) { zr[i] = true; zc[j] = true; }
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                if (zr[i] || zc[j]) matrix[i][j] = 0;
    }
};
