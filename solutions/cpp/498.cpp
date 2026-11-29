// 498. Diagonal Traverse
#include "common.h"
class Solution {
public:
    vector<int> findDiagonalOrder(vector<vector<int>>& mat) {
        // 双指针模拟对角线遍历，方向 d 控制转折。
        int n = (int)mat.size();
        int m = n ? (int)mat[0].size() : 0;
        vector<int> res;
        int i = 0, j = 0, d = 1;
        while (i < n && j < m) {
            res.push_back(mat[i][j]);
            if ((j + 1 < m && (i == 0 && d == 1)) || (i == n - 1 && d == -1)) {
                j += 1; d = -d;
            } else if ((i + 1 < n && (j == 0 && d == -1)) || (j == m - 1 && d == 1)) {
                i += 1; d = -d;
            } else if (d == 1) {
                i -= 1; j += 1;
            } else {
                i += 1; j -= 1;
            }
        }
        return res;
    }
};
