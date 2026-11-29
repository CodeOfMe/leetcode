// 54. Spiral Matrix
#include "common.h"
class Solution {
public:
    // 递归 DFS 模拟螺旋遍历，seen 记录已访问格子
    vector<int> spiralOrder(vector<vector<int>>& matrix) {
        vector<int> res;
        if (matrix.empty()) return res;
        int m = (int)matrix.size(), n = (int)matrix[0].size();
        vector<vector<bool>> seen(m, vector<bool>(n, false));

        function<void(int,int,int)> dfs = [&](int i, int j, char d) {
            seen[i][j] = true;
            res.push_back(matrix[i][j]);

            if (d == 'r') {            // 右
                if (j + 1 < n && !seen[i][j + 1]) dfs(i, j + 1, d);
                else if (i + 1 < m && !seen[i + 1][j]) dfs(i + 1, j, 'd'); // 下
            } else if (d == 'd') {     // 下
                if (i + 1 < m && !seen[i + 1][j]) dfs(i + 1, j, d);
                else if (j - 1 >= 0 && !seen[i][j - 1]) dfs(i, j - 1, 'l'); // 左
            } else if (d == 'l') {     // 左
                if (j - 1 >= 0 && !seen[i][j - 1]) dfs(i, j - 1, d);
                else if (i - 1 >= 0 && !seen[i - 1][j]) dfs(i - 1, j, 'u'); // 上
            } else {                   // 上
                if (i - 1 >= 0 && !seen[i - 1][j]) dfs(i - 1, j, d);
                else if (j + 1 < n && !seen[i][j + 1]) dfs(i, j + 1, 'r');
            }
        };

        dfs(0, 0, 'r'); // 从 (0,0) 开始，初始方向为右
        return res;
    }
};
