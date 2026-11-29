// 661. Image Smoother
#include "common.h"
class Solution {
public:
    // 对每个像素取自身及邻域有效像素的平均值（向下取整）
    vector<vector<int>> imageSmoother(vector<vector<int>>& M) {
        int m = M.size(), n = M[0].size();
        vector<vector<int>> grid(m, vector<int>(n, 0));
        int dx[9] = {0, -1, 1, 0, 0, -1, -1, 1, 1};
        int dy[9] = {0, 0, 0, -1, 1, -1, 1, 1, -1};
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                int sum = 0, cnt = 0;
                for (int t = 0; t < 9; t++) {
                    int ni = i + dx[t], nj = j + dy[t];
                    if (0 <= ni && ni < m && 0 <= nj && nj < n) {
                        sum += M[ni][nj];
                        cnt++;
                    }
                }
                grid[i][j] = sum / cnt;
            }
        }
        return grid;
    }
};
