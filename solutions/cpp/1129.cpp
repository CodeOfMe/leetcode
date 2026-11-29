// 1129. Shortest Path with Alternating Colors
#include "common.h"
class Solution {
public:
    vector<vector<vector<int>>> edge; // edge[i][0] 红色出边, edge[i][1] 蓝色出边
    vector<vector<int>> res;        // res[i][mod] 最短步数
    const int INF = 1e9;            // 对应 float('inf')

    // 从节点 i、颜色 mod 出发，步数 cnt（对应 Python 的 dfs）
    void dfs(int i, int mod, int cnt) {
        res[i][mod] = cnt;
        for (int v : edge[i][mod])
            if (cnt < res[v][1 - mod]) dfs(v, 1 - mod, cnt + 1);
    }

    vector<int> shortestAlternatingPaths(int n, vector<vector<int>>& red_edges, vector<vector<int>>& blue_edges) {
        edge.assign(n, vector<vector<int>>(2));
        res.assign(n, {INF, INF});
        for (auto& e : red_edges) edge[e[0]][0].push_back(e[1]);
        for (auto& e : blue_edges) edge[e[0]][1].push_back(e[1]);
        dfs(0, 0, 0); // 红色起点
        dfs(0, 1, 0); // 蓝色起点
        vector<int> out(n);
        for (int i = 0; i < n; i++) {
            int mn = min(res[i][0], res[i][1]);
            out[i] = (mn != INF) ? mn : -1;
        }
        return out;
    }
};
