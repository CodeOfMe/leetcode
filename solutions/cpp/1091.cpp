// 1091. Shortest Path in Binary Matrix
#include "common.h"
class Solution {
public:
    // 返回从左上角到右下角的最短路径长度（8 方向），如果无解返回 -1
    int shortestPathBinaryMatrix(vector<vector<int>>& grid) {
        int n = grid.size();
        // 起点为障碍物直接返回 -1
        if (grid[0][0] == 1) return -1;
        if (n == 1) return 1; // 起点即终点

        vector<pair<int,int>> bfs = {{0, 0}}; // 初始化 BFS 队列
        int cnt = 1;                           // 记录路径长度
        vector<vector<bool>> seen(n, vector<bool>(n, false));
        seen[0][0] = true;                     // 已访问集合

        const int dx[8] = {-1, 1, 0, 0, -1, 1, -1, 1};
        const int dy[8] = {0, 0, -1, 1, -1, 1, 1, -1};

        while (!bfs.empty()) {
            vector<pair<int,int>> newq; // 新的一轮可扩展结点列表
            for (auto [i, j] : bfs) {
                for (int d = 0; d < 8; d++) {
                    int x = i + dx[d], y = j + dy[d];
                    // 检查新结点的合法性
                    if (x >= 0 && x < n && y >= 0 && y < n && !seen[x][y] && grid[x][y] == 0) {
                        // 如果到达终点，返回路径长度
                        if (x == n - 1 && y == n - 1) return cnt + 1;
                        newq.push_back({x, y});
                        seen[x][y] = true; // 记录已访问
                    }
                }
            }
            cnt += 1;          // 更新步数
            bfs = move(newq);  // 移动到下一轮的可扩展结点列表
        }
        return -1; // 未找到路径
    }
};
