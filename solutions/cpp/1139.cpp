// 1139. Largest 1-Bordered Square
#include "common.h"
class Solution {
public:
    int largest1BorderedSquare(vector<vector<int>>& A) {
        int m = A.size(), n = A[0].size();
        vector<vector<int>> top = A, left = A; // 辅助数组预处理
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                if (A[i][j]) {
                    if (i) top[i][j] = top[i - 1][j] + 1;   // 上方连续 1
                    if (j) left[i][j] = left[i][j - 1] + 1; // 左方连续 1
                }
        // 倒序枚举边长 r，检查四条边是否都 >= r
        for (int r = min(m, n); r >= 1; r--)
            for (int i = 0; i <= m - r; i++)
                for (int j = 0; j <= n - r; j++)
                    if (min({top[i + r - 1][j], top[i + r - 1][j + r - 1],
                             left[i][j + r - 1], left[i + r - 1][j + r - 1]}) >= r)
                        return r * r;
        return 0;
    }
};
