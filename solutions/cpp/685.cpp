// 685. Redundant Connection II
#include "common.h"
class Solution {
public:
    vector<int> parent;
    int rootFind(int i) { return parent[i] == i ? i : rootFind(parent[i]); }

    vector<int> findRedundantDirectedConnection(vector<vector<int>>& edges) {
        int n = edges.size();
        // a=0 代表 Python 中的 None
        int a = 0, b = 0, c = 0;
        parent.assign(n + 1, 0);
        for (int i = 0; i < n; i++) {
            int v = edges[i][1];
            if (parent[v]) {
                a = parent[v];
                b = edges[i][0];
                c = v;
                edges[i][0] = 0;   // 把重复边起点置 0
            } else {
                parent[v] = edges[i][0];
            }
        }
        parent.resize(n + 1);
        for (int i = 0; i <= n; i++) parent[i] = i;

        for (int i = 0; i < n; i++) {
            int u = edges[i][0], v = edges[i][1];
            if (u) {
                if (rootFind(u) == v) {
                    if (a) return {a, c};
                    return {u, v};
                }
                parent[v] = u;
            }
        }
        return {b, c};
    }
};
