// 221. Maximal Square
#include "common.h"

class Solution {
public:
    // 忠实移植 Python：原算法把 char 单元格原地转成整数并复用，这里用 int 工作网格模拟。
    int maximalSquare(vector<vector<char>>& matrix) {
        int rows = matrix.size();
        if (rows == 0) return 0;
        int cols = matrix[0].size();
        vector<vector<int>> g(rows, vector<int>(cols));
        for (int i = 0; i < rows; i++)
            for (int j = 0; j < cols; j++)
                g[i][j] = matrix[i][j] - '0';

        int res = 0, count = 0;
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                if (g[i][j] != 0) {
                    count = 1;
                    if (j > 0 && g[i][j - 1] != 0) {
                        g[i][j] += g[i][j - 1];
                    }
                    if (i - 1 >= 0 && g[i - 1][j] != 0) {
                        int k = i - 1;
                        int currmin = INT_MAX; // 模拟 curr 列表的 min
                        while (k >= 0 && k >= i - g[i][j] + 1 && g[k][j] != 0) {
                            if (g[k][j] >= count + 1) {
                                currmin = min(currmin, g[k][j]);
                                if (currmin >= count + 1) count += 1;
                            } else {
                                break;
                            }
                            k -= 1;
                        }
                    }
                    res = max(res, count * count);
                }
            }
        }
        return res;
    }
};
