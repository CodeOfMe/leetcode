// 832. Flipping an Image
#include "common.h"
class Solution {
public:
    vector<vector<int>> flipAndInvertImage(vector<vector<int>>& A) {
        // 每行先水平翻转再逐位取反（1-x）
        for (auto& row : A) {
            reverse(row.begin(), row.end());
            for (int& x : row) x = 1 - x;
        }
        return A;
    }
};
