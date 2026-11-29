// 119. Pascal's Triangle II
#include "common.h"

class Solution {
public:
    // 返回杨辉三角的第 rowIndex 行（滚动一维数组迭代）
    vector<int> getRow(int rowIndex) {
        vector<int> row(rowIndex + 1, 0);
        row[0] = 1;                          // 初始行 [1]
        // 自上一层滚动生成到第 rowIndex 层
        for (int r = 1; r <= rowIndex; r++) {
            row[r] = 1;                      // 新行末元素为 1
            // 从右往左更新，避免覆盖
            for (int i = r - 1; i >= 1; i--)
                row[i] = row[i - 1] + row[i];
            row[0] = 1;
        }
        return row;
    }
};
