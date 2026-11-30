// 847. Shortest Path Visiting All Nodes
#include "common.h"
class Solution {
public:
    // 多源 BFS：状态为 (节点, 已访问节点位掩码)。从每个节点出发，
    // 第一次到达掩码全 1 的步数即答案。
    int shortestPathLength(vector<vector<int>>& graph) {
        int n = graph.size();
        int final_state = (1 << n) - 1;
        queue<array<int, 3>> q;                 // (node, steps, state)
        set<pair<int, int>> memo;               // (state, node)
        for (int i = 0; i < n; i++) {
            q.push({i, 0, 1 << i});
            memo.insert({1 << i, i});
        }
        while (!q.empty()) {
            auto [node, steps, state] = q.front(); q.pop();
            if (state == final_state) return steps;
            for (int v : graph[node]) {
                int ns = state | (1 << v);
                if (!memo.count({ns, v})) {
                    memo.insert({ns, v});
                    q.push({v, steps + 1, ns});
                }
            }
        }
        return 0;
    }
};
