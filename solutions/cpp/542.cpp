// 542. 01 Matrix
#include "common.h"
class Solution {
public:
    // 忠实移植 Python 的双向两次扫描 DP。Python 用 float("inf")，这里用足够大的 BIG。
    vector<vector<int>> updateMatrix(vector<vector<int>>& matrix) {
        int m = matrix.size();
        int n = m ? (int)matrix[0].size() : 0;
        const int BIG = 1000000;
        // 第一遍：非零设为 BIG，比较上方与左方
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (matrix[i][j] != 0) {
                    matrix[i][j] = BIG;
                    if (i > 0 && matrix[i - 1][j] + 1 < matrix[i][j])
                        matrix[i][j] = matrix[i - 1][j] + 1;
                    if (j > 0 && matrix[i][j - 1] + 1 < matrix[i][j])
                        matrix[i][j] = matrix[i][j - 1] + 1;
                }
            }
        }
        // 第二遍：比较下方与右方
        for (int i = m - 1; i >= 0; i--) {
            for (int j = n - 1; j >= 0; j--) {
                if (matrix[i][j] != 0) {
                    if (i + 1 < m && matrix[i + 1][j] + 1 < matrix[i][j])
                        matrix[i][j] = matrix[i + 1][j] + 1;
                    if (j + 1 < n && matrix[i][j + 1] + 1 < matrix[i][j])
                        matrix[i][j] = matrix[i][j + 1] + 1;
                }
            }
        }
        return matrix;
    }
};
