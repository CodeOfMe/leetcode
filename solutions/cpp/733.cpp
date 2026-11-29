// 733. Flood Fill
#include "common.h"
class Solution {
public:
    vector<vector<int>> floodFill(vector<vector<int>>& image, int sr, int sc, int newColor) {
        // 获取初始颜色和图片尺寸
        int old = image[sr][sc], m = image.size(), n = image[0].size();
        if (old != newColor) {  // 初始颜色不等于新颜色才填充
            deque<pair<int, int>> q;
            q.emplace_back(sr, sc);  // 队列以起点初始化
            while (!q.empty()) {
                auto [i, j] = q.front();
                q.pop_front();
                image[i][j] = newColor;  // 更新当前位置颜色
                // 遍历四个方向
                const int dx[4] = {-1, 1, 0, 0};
                const int dy[4] = {0, 0, -1, 1};
                for (int d = 0; d < 4; d++) {
                    int x = i + dx[d], y = j + dy[d];
                    if (x >= 0 && x < m && y >= 0 && y < n && image[x][y] == old) {
                        q.emplace_back(x, y);  // 符合条件的位置入队
                    }
                }
            }
        }
        return image;
    }
};
