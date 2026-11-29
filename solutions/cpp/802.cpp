// 802. Find Eventual Safe States
#include "common.h"
class Solution {
public:
    // DFS 三色标记：visited==0 本轮回路中，1 安全，-1 未访问。
    vector<vector<int>>* ggraph;
    vector<int> visited;
    vector<int> res;

    bool explore(int i) {
        visited[i] = 0;
        for (int v : (*ggraph)[i]) {
            if (visited[v] == 0 || (visited[v] == -1 && explore(v))) return true;
        }
        visited[i] = 1;
        res.push_back(i);
        return false;
    }

    vector<int> eventualSafeNodes(vector<vector<int>>& graph) {
        ggraph = &graph;
        visited.assign(graph.size(), -1);
        res.clear();
        for (int i = 0; i < (int)graph.size(); i++) {
            if (visited[i] == -1) explore(i);
        }
        sort(res.begin(), res.end());
        return res;
    }
};
