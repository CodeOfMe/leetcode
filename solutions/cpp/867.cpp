// 867. Transpose Matrix
#include "common.h"
class Solution {
public:
    // 矩阵转置：外层遍历列 j，内层遍历行 i，输出 out[j][i] = A[i][j]
    vector<vector<int>> transpose(vector<vector<int>>& A) {
        int m = A.size(), n = A[0].size();
        vector<vector<int>> out(n, vector<int>(m));
        for (int j = 0; j < n; j++)
            for (int i = 0; i < m; i++)
                out[j][i] = A[i][j];
        return out;
    }
};
