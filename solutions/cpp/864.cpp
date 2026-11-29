// 864. Shortest Path to Get All Keys
#include "common.h"
class Solution {
public:
    // 状态压缩 BFS（优先队列按步数），找收集所有钥匙的最短路径
    int shortestPathAllKeys(vector<string>& grid) {
        int m = grid.size(), n = grid[0].size(), final = 0, si = 0, sj = 0;
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++) {
                char ch = grid[i][j];
                if (ch >= 'a' && ch <= 'f') final |= 1 << (ch - 'a');
                else if (ch == '@') { si = i; sj = j; }
            }
        // 优先队列元素 (moves, x, y, state)，用 greater 实现小顶堆
        using Node = tuple<int, int, int, int>;
        priority_queue<Node, vector<Node>, greater<Node>> q;
        set<tuple<int, int, int>> memo;
        q.push({0, si, sj, 0});

        int dx[4] = {-1, 1, 0, 0}, dy[4] = {0, 0, -1, 1};
        while (!q.empty()) {
            auto [moves, i, j, state] = q.top();
            q.pop();
            if (state == final) return moves;
            for (int d = 0; d < 4; d++) {
                int x = i + dx[d], y = j + dy[d];
                if (x < 0 || x >= m || y < 0 || y >= n) continue;
                char ch = grid[x][y];
                if (ch == '#') continue;
                // 锁门没钥匙跳过
                if (ch >= 'A' && ch <= 'F' && !(state & (1 << (ch - 'A')))) continue;
                int newState = state;
                if (ch >= 'a' && ch <= 'f') newState |= 1 << (ch - 'a');
                auto key = make_tuple(newState, x, y);
                if (!memo.count(key)) {
                    memo.insert(key);
                    q.push({moves + 1, x, y, newState});
                }
            }
        }
        return -1;
    }
};
