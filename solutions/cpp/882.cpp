// 882. Reachable Nodes In Subdivided Graph
#include "common.h"
class Solution {
public:
    int reachableNodes(vector<vector<int>>& edges, int M, int N) {
        // 邻接表 adj[i][j] = {len, left}
        vector<unordered_map<int, array<int, 2>>> adj(N);
        for (auto& e : edges) {
            int a = e[0], b = e[1], l = e[2];
            adj[a][b] = {l, 0};
            adj[b][a] = {l, 0};
        }
        vector<char> seen(N, 0);
        // 队列元素 (node, moves, pre)
        vector<array<int, 3>> q = {{0, M, -1}};
        // BFS：逐层扩展，更新每条边可达步数上限
        while (!q.empty()) {
            vector<array<int, 3>> newq;
            for (auto& it : q) {
                int i = it[0], moves = it[1], pre = it[2];
                seen[i] = 1;
                for (auto& kv : adj[i]) {
                    int j = kv.first;
                    auto& rec = kv.second; // {len, left}
                    if (moves > rec[1]) {
                        rec[1] = moves;
                        // 能穿过这条边且非前驱则继续扩展
                        if (moves > rec[0] && j != pre)
                            newq.push_back({j, moves - rec[0] - 1, i});
                    }
                }
            }
            q = newq;
        }
        // 每条边上可达子节点数 = min(两端 left 之和, len)，再加上已访问节点数
        int ans = 0;
        for (auto& e : edges) {
            int a = e[0], b = e[1], l = e[2];
            ans += min(adj[a][b][1] + adj[b][a][1], l);
        }
        int seenCnt = 0;
        for (int i = 0; i < N; i++) if (seen[i]) seenCnt++;
        return ans + seenCnt;
    }
};
