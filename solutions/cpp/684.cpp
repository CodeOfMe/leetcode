// 684. Redundant Connection
#include "common.h"
class Solution {
    vector<int> parent;
    int findRoot(int x) {
        if (parent[x] == 0) return x;
        return parent[x] = findRoot(parent[x]);   // 路径压缩
    }
public:
    vector<int> findRedundantConnection(vector<vector<int>>& edges) {
        parent.assign(edges.size() + 1, 0);
        vector<int> res = {0, 0};
        for (auto& e : edges) {
            int x = e[0], y = e[1];
            int rx = findRoot(x - 1), ry = findRoot(y - 1);
            if (rx != ry) parent[rx] = ry;   // 合并
            else res = {x, y};               // 合并失败即冗余边
        }
        return res;
    }
};
