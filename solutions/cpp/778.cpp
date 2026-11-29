// 778. Swim in Rising Water
#include "common.h"
#include <array>
#include <functional>
class Solution {
public:
    // 用最小堆解决游泳问题：每次取当前高度最小且未访问的格子。
    int swimInWater(vector<vector<int>>& grid) {
        int n = grid.size();
        // 小顶堆，元素 (height, i, j)
        priority_queue<array<int,3>, vector<array<int,3>>, greater<array<int,3>>> heap;
        vector<vector<bool>> visited(n, vector<bool>(n, false));
        int res = 0;
        heap.push({grid[0][0], 0, 0});
        visited[0][0] = true;
        int dx[4] = {-1, 1, 0, 0}, dy[4] = {0, 0, -1, 1};
        while (true) {
            auto cur = heap.top(); heap.pop();
            int d = cur[0], i = cur[1], j = cur[2];
            if (d > res) res = d;
            if (i == n - 1 && j == n - 1) return res;
            for (int k = 0; k < 4; k++) {
                int x = i + dx[k], y = j + dy[k];
                if (x >= 0 && x < n && y >= 0 && y < n && !visited[x][y]) {
                    visited[x][y] = true;
                    heap.push({grid[x][y], x, y});
                }
            }
        }
    }
};
