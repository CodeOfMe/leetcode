// 675. Cut Off Trees for Golf Event
#include "common.h"

class Solution {
public:
    // 用 0-1 BFS 计算从起点 (sr,sc) 到终点 (tr,tc) 的最短距离。
    // 向目标方向的边权 0（压入队首），远离目标的边权 1（压入队尾）。
    int hadlocks(vector<vector<int>>& forest, int sr, int sc, int tr, int tc) {
        int R = forest.size(), C = forest[0].size();
        set<pair<int, int>> processed;
        deque<tuple<int, int, int>> dq; // (detours, r, c)
        dq.emplace_back(0, sr, sc);
        while (!dq.empty()) {
            auto [detours, r, c] = dq.front();
            dq.pop_front();
            if (!processed.count({r, c})) {
                processed.insert({r, c});
                if (r == tr && c == tc)
                    return abs(sr - tr) + abs(sc - tc) + 2 * detours;
                // 四个方向，closer 表示该步是否更接近目标
                int dirs[4][3] = {{r - 1, c, r > tr}, {r + 1, c, r < tr},
                                  {r, c - 1, c > tc}, {r, c + 1, c < tc}};
                for (auto& d : dirs) {
                    int nr = d[0], nc = d[1], closer = d[2];
                    if (nr >= 0 && nr < R && nc >= 0 && nc < C && forest[nr][nc]) {
                        if (closer) dq.emplace_front(detours, nr, nc);
                        else dq.emplace_back(detours + 1, nr, nc);
                    }
                }
            }
        }
        return -1;
    }

    // 把所有树按高度排序，依次累加相邻两点间最短距离。
    int cutOffTree(vector<vector<int>>& forest) {
        vector<tuple<int, int, int>> trees; // (height, r, c)
        for (int r = 0; r < (int)forest.size(); r++)
            for (int c = 0; c < (int)forest[0].size(); c++)
                if (forest[r][c] > 1) trees.emplace_back(forest[r][c], r, c);
        sort(trees.begin(), trees.end());
        int sr = 0, sc = 0, ans = 0;
        for (auto& [_, tr, tc] : trees) {
            int d = hadlocks(forest, sr, sc, tr, tc);
            if (d < 0) return -1;
            ans += d;
            sr = tr; sc = tc;
        }
        return ans;
    }
};
