// 566. Reshape the Matrix
#include "common.h"
class Solution {
public:
    // 展平后按 r*c 重组；若元素总数不符则返回原矩阵
    vector<vector<int>> matrixReshape(vector<vector<int>>& nums, int r, int c) {
        int m = nums.size(), n = nums[0].size();
        // 展平为一维
        vector<int> flat;
        for (auto& row : nums) for (int x : row) flat.push_back(x);
        // 元素总数不符，返回原矩阵
        if (r * c != (int)flat.size()) return nums;
        // 按要求分割重组为 r 行 c 列
        vector<vector<int>> out(r, vector<int>(c));
        for (int i = 0; i < r; i++)
            for (int j = 0; j < c; j++)
                out[i][j] = flat[c * i + j];
        return out;
    }
};
