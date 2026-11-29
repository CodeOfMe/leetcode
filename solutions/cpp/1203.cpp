// 1203. Sort Items by Groups Respecting Dependencies
#include "common.h"
class Solution {
public:
    // Kahn 拓扑排序；返回排序结果，若成环返回空
    vector<int> topo_sort(const vector<int>& points, unordered_map<int, unordered_set<int>>& pre,
                          unordered_map<int, unordered_set<int>>& suc) {
        vector<int> order;
        vector<int> sources;
        for (int p : points) if (pre[p].empty()) sources.push_back(p);
        while (!sources.empty()) {
            int s = sources.back();
            sources.pop_back();
            order.push_back(s);
            for (int u : suc[s]) {
                pre[u].erase(s);
                if (pre[u].empty()) sources.push_back(u);
            }
        }
        if ((int)order.size() != (int)points.size()) return {};
        return order;
    }

    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        // 给未分组物品分配新组号
        for (int i = 0; i < n; i++)
            if (group[i] == -1) group[i] = m++;

        unordered_map<int, vector<int>> group2item;
        for (int i = 0; i < n; i++) group2item[group[i]].push_back(i);

        // 组间图 g_pre/g_suc，组内物品图 t_pre/t_suc
        unordered_map<int, unordered_set<int>> g_pre, g_suc, t_pre, t_suc;
        for (int i = 0; i < n; i++) {
            for (int j : beforeItems[i]) {
                if (group[i] == group[j]) { t_pre[i].insert(j); t_suc[j].insert(i); }
                else { g_pre[group[i]].insert(group[j]); g_suc[group[j]].insert(group[i]); }
            }
        }

        // 先对组拓扑排序
        vector<int> allGroups;
        for (auto& [g, _] : group2item) allGroups.push_back(g);
        vector<int> groups_order = topo_sort(allGroups, g_pre, g_suc);
        if (groups_order.empty() && !allGroups.empty()) return {};

        // 再对每个组内物品拓扑排序
        vector<int> t_order;
        for (int g : groups_order) {
            vector<int> items = group2item[g];
            vector<int> i_order = topo_sort(items, t_pre, t_suc);
            if ((int)i_order.size() != (int)items.size()) return {};
            t_order.insert(t_order.end(), i_order.begin(), i_order.end());
        }
        return (int)t_order.size() == n ? t_order : vector<int>{};
    }
};
