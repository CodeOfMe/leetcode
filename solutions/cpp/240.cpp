// 240. Search a 2D Matrix II
#include "common.h"
class Solution {
public:
    bool searchMatrix(vector<vector<int>>& matrix, int target) {
        // 只要任意一行包含目标值，矩阵即包含目标值
        for (auto& row : matrix) {
            if (find(row.begin(), row.end(), target) != row.end())
                return true;
        }
        return false;
    }
};
