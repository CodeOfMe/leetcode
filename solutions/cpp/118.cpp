// 118. Pascal's Triangle
#include "common.h"

class Solution {
public:
    // 生成杨辉三角的前 numRows 行
    vector<vector<int>> generate(int numRows) {
        vector<vector<int>> res;
        if (numRows <= 0) return res;        // 非正返回空
        res.push_back({1});                  // 首行 [1]
        for (int r = 1; r < numRows; r++) {
            vector<int> row(r + 1, 1);       // 首尾固定为 1
            // 中间元素为上一行相邻两元素之和
            for (int i = 1; i < r; i++)
                row[i] = res[r - 1][i - 1] + res[r - 1][i];
            res.push_back(row);
        }
        return res;
    }
};
