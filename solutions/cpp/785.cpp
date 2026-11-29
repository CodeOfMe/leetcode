// 785. Is Graph Bipartite?
#include "common.h"
class Solution {
public:
    // 深度优先搜索：给邻接点分配相反的"侧"，若发现同侧冲突返回 false
    bool dfs(int node, vector<int>& side, vector<vector<int>>& graph) {
        for (int v : graph[node]) {
            if (side[v] == 0) {
                side[v] = -side[node];
                if (!dfs(v, side, graph)) return false;
            } else if (side[v] == side[node]) {
                return false;
            }
        }
        return true;
    }

    // 判断图是否为二分图
    bool isBipartite(vector<vector<int>>& graph) {
        vector<int> side(graph.size(), 0);   // 0 表示未访问
        for (int i = 0; i < (int)graph.size(); i++) {
            if (side[i] == 0) side[i] = 1;
            if (!dfs(i, side, graph)) return false;
        }
        return true;
    }
};
