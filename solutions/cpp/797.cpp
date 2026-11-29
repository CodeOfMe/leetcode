// 797. All Paths From Source to Target
#include "common.h"
class Solution {
public:
    // DFS：从源点出发，到达目标节点时记录当前路径。
    vector<vector<int>> res;
    vector<vector<int>> allPathsSourceTarget(vector<vector<int>>& graph) {
        res.clear();
        vector<int> path;
        dfs(graph, 0, path);
        return res;
    }
private:
    void dfs(vector<vector<int>>& graph, int i, vector<int>& q) {
        q.push_back(i);
        if (i == (int)graph.size() - 1) {
            res.push_back(q);
        }
        for (int index : graph[i]) {
            dfs(graph, index, q);
        }
        q.pop_back();
    }
};
