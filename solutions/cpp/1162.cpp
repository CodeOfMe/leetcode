// 1162. As Far from Land as Possible
#include "common.h"
class Solution {
public:
    int maxDistance(vector<vector<int>>& grid) {
        int n = grid.size();
        // q 存当前层(编码 i*n+j)，逐层扩散，与 Python 一致
        vector<int> q;
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                if (grid[i][j]) q.push_back(i * n + j);
        int d = -1;
        int dirs[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
        while (!q.empty() && (int)q.size() != n * n) {
            vector<int> Q;
            for (int cur : q) {
                int i = cur / n, j = cur % n;
                for (int k = 0; k < 4; k++) {
                    int x = i + dirs[k][0], y = j + dirs[k][1];
                    if (x >= 0 && x < n && y >= 0 && y < n && grid[x][y] == 0) {
                        grid[x][y] = 1;
                        Q.push_back(x * n + y);
                    }
                }
            }
            q = move(Q);
            d += 1;
        }
        return d;
    }
};
