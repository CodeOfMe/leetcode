// 766. Toeplitz Matrix
#include "common.h"
class Solution {
public:
    // 判断矩阵是否为托普利茨矩阵：每个元素都等于其左上方元素。
    bool isToeplitzMatrix(vector<vector<int>>& matrix) {
        int m = matrix.size(), n = matrix[0].size();
        for (int i = 1; i < m; i++)
            for (int j = 1; j < n; j++)
                if (matrix[i][j] != matrix[i - 1][j - 1]) return false;
        return true;
    }
};
