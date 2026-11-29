// 1210. Minimum Moves to Reach Target with Rotations
#include "common.h"
class Solution {
public:
    // 状态 (i, j, hv)：蛇头在 (i,j)。hv=0 水平（占 (i,j-1),(i,j)），hv=1 竖直（占 (i-1,j),(i,j)）
    // BFS 逐层扩展，记录已访问状态
    int minimumMoves(vector<vector<int>>& grid) {
        int n = grid.size();
        auto key = [&](int i, int j, int hv) { return (i * n + j) * 2 + hv; };
        vector<char> seen(n * n * 2, 0);
        vector<array<int,3>> q{{0, 1, 0}}; // 初始：水平，头在 (0,1)
        seen[key(0, 1, 0)] = 1;
        int steps = 0;
        while (!q.empty()) {
            vector<array<int,3>> nw;
            for (auto& st : q) {
                int i = st[0], j = st[1], hv = st[2];
                // 到达终点且水平
                if (i == n - 1 && j == n - 1 && !hv) return steps;
                if (hv) {
                    // 竖直：向下平移
                    if (i < n - 1 && grid[i + 1][j] == 0) {
                        int k = key(i + 1, j, 1);
                        if (!seen[k]) { seen[k] = 1; nw.push_back({i + 1, j, 1}); }
                    }
                    // 竖直：向右平移 + 旋转成水平
                    if (j + 1 < n && grid[i][j + 1] == 0 && grid[i - 1][j + 1] == 0) {
                        int k1 = key(i, j + 1, 1);
                        if (!seen[k1]) { seen[k1] = 1; nw.push_back({i, j + 1, 1}); }
                        int k0 = key(i - 1, j + 1, 0);
                        if (!seen[k0]) { seen[k0] = 1; nw.push_back({i - 1, j + 1, 0}); }
                    }
                } else {
                    // 水平：向右平移
                    if (j + 1 < n && grid[i][j + 1] == 0) {
                        int k = key(i, j + 1, 0);
                        if (!seen[k]) { seen[k] = 1; nw.push_back({i, j + 1, 0}); }
                    }
                    // 水平：向下平移 + 旋转成竖直
                    if (i + 1 < n && grid[i + 1][j] == 0 && grid[i + 1][j - 1] == 0) {
                        int k0 = key(i + 1, j, 0);
                        if (!seen[k0]) { seen[k0] = 1; nw.push_back({i + 1, j, 0}); }
                        int k1 = key(i + 1, j - 1, 1);
                        if (!seen[k1]) { seen[k1] = 1; nw.push_back({i + 1, j - 1, 1}); }
                    }
                }
            }
            q = std::move(nw);
            steps++;
        }
        return -1;
    }
};
