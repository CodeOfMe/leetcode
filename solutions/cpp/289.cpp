// 289. Game of Life
#include "common.h"
class Solution {
public:
    void gameOfLife(vector<vector<int>>& board) {
        int m = board.size(), n = board[0].size();
        // 创建一个新的矩阵用于存储新的状态
        vector<vector<int>> matrix(m, vector<int>(n, 0));
        // 8 个邻居方向
        int dirs[8][2] = {{-1,0},{1,0},{0,-1},{0,1},{-1,-1},{1,1},{-1,1},{1,-1}};

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                int cnt = 0;
                // 计算当前元素周围的存活细胞数量
                for (auto& d : dirs) {
                    int x = i + d[0], y = j + d[1];
                    if (x >= 0 && x < m && y >= 0 && y < n && board[x][y] == 1)
                        cnt++;
                }
                // 活细胞且 2<=cnt<=3 存活；死细胞且 cnt==3 复活
                if ((board[i][j] && cnt >= 2 && cnt <= 3) || (!board[i][j] && cnt == 3))
                    matrix[i][j] = 1;
            }
        }
        // 将原矩阵的状态更新为新的状态
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                board[i][j] = matrix[i][j];
    }
};
