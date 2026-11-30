// 407. Trapping Rain Water II
#include "common.h"

class Solution {
public:
    // 计算给定高度地图中的雨水量
    int trapRainWater(vector<vector<int>>& heightMap) {
        using T = tuple<int, int, int>;  // (高度, i, j)
        int m = heightMap.size();
        int n = m ? (int)heightMap[0].size() : 0;
        if (m < 3 || n < 3) return 0;

        // 小根堆，按高度排序
        priority_queue<T, vector<T>, greater<T>> pq;
        long long trapped = 0;

        // 将外圈的格子加入堆中，并标记为已访问（-1）
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (i == 0 || i == m - 1 || j == 0 || j == n - 1) {
                    pq.emplace(heightMap[i][j], i, j);
                    heightMap[i][j] = -1;
                }
            }
        }

        const int dx[4] = {1, -1, 0, 0};
        const int dy[4] = {0, 0, 1, -1};

        // 处理堆中的每一个格子
        while (!pq.empty()) {
            auto [h, i, j] = pq.top();
            pq.pop();
            for (int d = 0; d < 4; d++) {
                int x = i + dx[d], y = j + dy[d];
                // 检查是否为内部格子且未访问
                if (x > 0 && x < m - 1 && y > 0 && y < n - 1 && heightMap[x][y] != -1) {
                    // 计算并累加能存储的水量
                    trapped += max(h - heightMap[x][y], 0);
                    // 将当前格子加入堆中（边界取较大者）
                    pq.emplace(max(heightMap[x][y], h), x, y);
                    heightMap[x][y] = -1;  // 标记为已访问
                }
            }
        }
        return (int)trapped;
    }
};
