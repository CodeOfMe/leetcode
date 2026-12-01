// 1036. Escape a Large Maze
#include "common.h"

class Solution {
    // 坐标打包成一个 64 位整数做哈希键：i * 1000000 + j（坐标不超过 10^6）。
    static long long key2(int i, int j) {
        return (long long)i * 1000000 + (long long)j;
    }

    // check：从 start 出发的 BFS。blocked 至多 nblk 个格子，最多能围住 limit = nblk*(nblk-1)/2 个格子。
    // 碰到 end 返回 true；访问格子数超过 limit 说明起点没被围死，返回 true；BFS 在 limit 内耗尽则被围住，返回 false。
    bool check(const unordered_set<long long>& blocked, int nblk,
               const vector<int>& start, const vector<int>& end) {
        int si = start[0], sj = start[1];
        int ti = end[0], tj = end[1];
        if (si == ti && sj == tj) return true;

        int limit = nblk * (nblk - 1) / 2; // 最多能被围住的格子数

        deque<long long> q;
        q.push_back(key2(si, sj));
        unordered_set<long long> vis;
        vis.insert(key2(si, sj));

        while (!q.empty()) {
            long long cur = q.front(); q.pop_front();
            int i = (int)(cur / 1000000);
            int j = (int)(cur % 1000000);
            for (int d = 0; d < 4; d++) {
                int x = i, y = j;
                if (d == 0) x++;
                else if (d == 1) x--;
                else if (d == 2) y++;
                else y--;
                if (x < 0 || x >= 1000000 || y < 0 || y >= 1000000) continue;
                long long k = key2(x, y);
                if (vis.count(k) || blocked.count(k)) continue;
                if (x == ti && y == tj) return true; // 到达终点
                vis.insert(k);
                if ((int)vis.size() > limit) return true; // 没被围死
                q.push_back(k);
            }
        }
        return false; // BFS 在 limit 内耗尽，被围住
    }

public:
    bool isEscapePossible(vector<vector<int>>& blocked, vector<int>& source, vector<int>& target) {
        if (blocked.empty()) return true; // 没有被阻塞的格子，直接可达

        unordered_set<long long> bset;
        for (const auto& b : blocked) bset.insert(key2(b[0], b[1]));
        int nblk = (int)bset.size(); // 去重后的 blocked 数量

        return check(bset, nblk, source, target) && check(bset, nblk, target, source);
    }
};
