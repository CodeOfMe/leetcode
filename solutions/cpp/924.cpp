// 924. Minimize Malware Spread
#include "common.h"
class Solution {
public:
    vector<vector<int>> g;
    vector<int> initials;   // 标记是否初始感染
    vector<int> nodes;      // dfs 访问集
    map<int, vector<int>> rank; // 连通分量大小 -> 唯一初始感染节点列表

    void dfs(int i) {
        nodes[i] = 1;
        for (int j = 0; j < (int)g[i].size(); j++)
            if (g[i][j] && !nodes[j]) dfs(j);
    }

    // 找到移除后能减少最多感染节点的初始节点；若无则返回最小的初始节点
    int minMalwareSpread(vector<vector<int>>& graph, vector<int>& initial) {
        g = graph;
        int n = graph.size();
        initials.assign(n, 0);
        set<int> initialSet(initial.begin(), initial.end());
        for (int v : initialSet) initials[v] = 1;

        // 遍历排序后的唯一初始感染节点
        for (int node : initialSet) {
            nodes.assign(n, 0);
            dfs(node);
            // 检查当前节点是否是该连通分量内唯一的初始感染节点
            vector<int> comp;
            for (int i = 0; i < n; i++) if (nodes[i]) comp.push_back(i);
            set<int> inter;
            for (int i : comp) if (initials[i]) inter.insert(i);
            if (inter.size() == 1 && inter.count(node))
                rank[(int)comp.size()].push_back(node);
        }
        if (rank.empty()) return *initialSet.begin();   // 最小初始节点
        return rank.rbegin()->second[0];
    }
};
