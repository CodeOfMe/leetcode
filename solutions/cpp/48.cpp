// 48. Rotate Image
#include "common.h"
class Solution {
public:
    void rotate(vector<vector<int>>& matrix) {
        // 顺时针旋转 90 度：等价于先转置，再左右翻转每一行。
        // 原 Python: matrix[:] = [[row[i] for row in matrix[::-1]] ...]
        int n = (int)matrix.size();
        // 转置
        for (int i = 0; i < n; i++)
            for (int j = i + 1; j < n; j++)
                swap(matrix[i][j], matrix[j][i]);
        // 每行水平翻转
        for (int i = 0; i < n; i++)
            reverse(matrix[i].begin(), matrix[i].end());
    }
};
