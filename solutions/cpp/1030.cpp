// 1030. Matrix Cells in Distance Order
#include "common.h"

class Solution {
public:
    // 从 (r0,c0) 做逐层 BFS，天然按曼哈顿距离不递减输出。
    vector<vector<int>> allCellsDistOrder(int R, int C, int r0, int c0) {
        vector<vector<int>> res;
        vector<vector<char>> seen(R, vector<char>(C, 0));
        vector<vector<int>> bfs{{r0, c0}};
        seen[r0][c0] = 1;

        while (!bfs.empty()) {
            for (auto& cell : bfs) res.push_back(cell);   // 当前层加入结果
            vector<vector<int>> next;
            for (auto& cell : bfs) {
                int i = cell[0], j = cell[1];
                int dx[4] = {i - 1, i + 1, i, i};
                int dy[4] = {j, j, j + 1, j - 1};   // 与 Python 同序：上、下、右、左
                for (int k = 0; k < 4; k++) {
                    int x = dx[k], y = dy[k];
                    if (x >= 0 && x < R && y >= 0 && y < C && !seen[x][y]) {
                        seen[x][y] = 1;
                        next.push_back({x, y});
                    }
                }
            }
            bfs = next;
        }
        return res;
    }
};
