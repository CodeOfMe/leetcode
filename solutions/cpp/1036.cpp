// 1036. Escape a Large Maze
#include "common.h"

class Solution {
    // 坐标打包成一个 64 位整数做哈希键：i * 1000000 + j（坐标不超过 10^6）。
    static long long key2(int i, int j) {
        return (long long)i * 1000000 + (long long)j;
    }

    // check：从 start 出发的分层 BFS，最多扩展 blocked.size() 层。
    // 某一层里碰到 end 就返回 true；层数耗尽或队列空仍未碰到就返回 false。
    // 注意（忠实移植 Python 原题解的结果）：Python 里 while 被 break 时 check 返回
    // None（假值），并没有按 LeetCode 官方解法那样再 return True，所以「没被围住」
    // 的用例（如官方示例 3）会判成 false。这里行为与 python3/1036.py 完全一致。
    bool check(const unordered_set<long long>& blocked, const vector<int>& start,
               const vector<int>& end) {
        int si = start[0], sj = start[1];
        int ti = end[0], tj = end[1];

        int level = 0;
        deque<long long> q;
        q.push_back(key2(si, sj));
        unordered_set<long long> vis;

        while (!q.empty()) {
            int layerSize = (int)q.size(); // 本层处理的个数
            for (int _ = 0; _ < layerSize; _++) {
                long long cur = q.front();
                q.pop_front();
                int i = (int)(cur / 1000000);
                int j = (int)(cur % 1000000);
                if (i == ti && j == tj) return true; // 到达终点

                for (int d = 0; d < 4; d++) {
                    int x = i + (d == 0 ? 1 : (d == 1 ? -1 : 0));
                    int y = j + (d == 2 ? 1 : (d == 3 ? -1 : 0));
                    if (x < 0 || x >= 1000000 || y < 0 || y >= 1000000) continue;
                    long long k = key2(x, y);
                    if (vis.count(k) || blocked.count(k)) continue;
                    vis.insert(k);
                    q.push_back(k);
                }
            }
            level += 1;
            if (level == (int)blocked.size()) break; // 步数达到 blocked 数量，提前终止
        }
        return false; // 队列空（或层数耗尽）都没到终点
    }

public:
    bool isEscapePossible(vector<vector<int>>& blocked, vector<int>& source, vector<int>& target) {
        if (blocked.empty()) return true; // 没有被阻塞的格子，直接可达

        unordered_set<long long> bset;
        for (const auto& b : blocked) bset.insert(key2(b[0], b[1]));

        return check(bset, source, target) && check(bset, target, source);
    }
};
