// 947. Most Stones Removed with Same Row or Column
#include "common.h"
class Solution {
public:
    // 移除石子问题：DFS 统计独立岛数量，答案 = 石子数 - 岛数。
    // points 存所有点；rows/cols 是行、列索引。从每个仍在 points 的点起 DFS，
    // 沿同行/同列且仍在 points 的点递归，并 discard 访问过的点。
    int removeStones(vector<vector<int>>& stones) {
        unordered_set<long long> points;
        unordered_map<int, vector<int>> rows, cols;
        for (auto& s : stones) {
            points.insert(((long long)s[0] << 32) | (unsigned int)s[1]);
            rows[s[0]].push_back(s[1]);
            cols[s[1]].push_back(s[0]);
        }
        int island = 0;
        function<void(int,int)> dfs = [&](int i, int j) {
            points.erase(((long long)i << 32) | (unsigned int)j);
            for (int y : rows[i])
                if (points.count(((long long)i << 32) | (unsigned int)y)) dfs(i, y);
            for (int x : cols[j])
                if (points.count(((long long)x << 32) | (unsigned int)j)) dfs(x, j);
        };
        for (auto& s : stones) {
            if (points.count(((long long)s[0] << 32) | (unsigned int)s[1])) {
                dfs(s[0], s[1]);
                island++;
            }
        }
        return (int)stones.size() - island;
    }
};
