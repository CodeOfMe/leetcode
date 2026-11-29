// 1072. Flip Columns For Maximum Number of Equal Rows
#include "common.h"
class Solution {
public:
    // 计算在矩阵中通过翻转列操作可以使得相同的最大行数
    int maxEqualRowsAfterFlips(vector<vector<int>>& matrix) {
        int res = 0;
        // 遍历每一行
        for (auto& row : matrix) {
            // 获取当前行的反向序列
            vector<int> inv(row.size());
            for (int c = 0; c < (int)row.size(); c++) inv[c] = 1 - row[c];
            // 检查当前行及其反转行在矩阵中出现的次数，并更新最大值
            int cnt = 0;
            for (auto& r : matrix)
                if (r == row || r == inv) cnt++;
            res = max(res, cnt);
        }
        return res;
    }
};
