// 598. Range Addition II
#include "common.h"

class Solution {
public:
    int maxCount(int m, int n, vector<vector<int>>& ops) {
        if (ops.empty()) {
            // 如果没有操作，返回整个矩阵的大小
            return m * n;
        }
        int min_row = ops[0][0], min_col = ops[0][1]; // 操作中的最小行数和最小列数
        for (auto& op : ops) {
            min_row = min(min_row, op[0]);
            min_col = min(min_col, op[1]);
        }
        // 最大可能的小矩形个数为：最小行数 * 最小列数
        return min_row * min_col;
    }
};
