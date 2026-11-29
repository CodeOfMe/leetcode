// 928. Minimize Malware Spread II
#include "common.h"
class Solution {
public:
    vector<vector<int>> g;
    vector<int> initials;   // 是否初始感染
    vector<int> seen;       // 当前 dfs 访问集（对应 Python 闭包里的 seen）

    // 返回 true 表示从 i 出发能到达的"未访问"区域内不含任何初始感染节点
    bool dfs(int i) {
        seen[i] = 1;
        for (int j = 0; j < (int)g[i].size(); j++) {
            if (g[i][j] && !seen[j]) {
                bool cond;
                if (initials[j]) cond = true;       // j in initials
                else cond = !dfs(j);                 // not dfs(j)
                if (cond) return false;              // any(...) 命中
            }
        }
        return true;
    }

    // 找到移除后能减少最多感染节点的初始节点
    int minMalwareSpread(vector<vector<int>>& graph, vector<int>& initial) {
        g = graph;
        int n = graph.size();
        initials.assign(n, 0);
        for (int v : initial) initials[v] = 1;
        int res = *min_element(initial.begin(), initial.end());
        set<int> initialSet(initial.begin(), initial.end());

        int mx = 1;
        for (int node : initialSet) {           // 已按升序遍历
            vector<int> impact(n, 0);
            int impactCount = 0;
            for (int j = 0; j < n; j++) {
                seen.assign(n, 0);               // seen = {node}
                seen[node] = 1;
                if (g[node][j] && !initials[j] && dfs(j)) {
                    for (int i = 0; i < n; i++)
                        if (seen[i] && !impact[i]) { impact[i] = 1; impactCount++; }
                }
            }
            if (impactCount > mx) { res = node; mx = impactCount; }
        }
        return res;
    }
};
