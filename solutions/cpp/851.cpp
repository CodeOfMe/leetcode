// 851. Loud and Rich
#include "common.h"

class Solution {
public:
    vector<vector<int>> edges;
    vector<int> memo, res;
    vector<int> q;

    // DFS + 记忆化：返回节点 i 及其所有更富有的邻居中安静值最小的人
    int explore(int i) {
        if (memo[i] != -1) return memo[i];
        int cur_min = i;
        for (int v : edges[i]) {
            int cur = explore(v);
            if (q[cur] < q[cur_min]) cur_min = cur;
        }
        return res[i] = memo[i] = cur_min;
    }

    vector<int> loudAndRich(vector<vector<int>>& richer, vector<int>& quiet) {
        int n = (int)quiet.size();
        edges.assign(n, {});
        memo.assign(n, -1);
        res.resize(n);
        q = quiet;
        for (int i = 0; i < n; i++) res[i] = i;
        // edges[p] 收集所有比 p 富有的人
        for (auto& rp : richer) edges[rp[1]].push_back(rp[0]);
        for (int i = 0; i < n; i++) explore(i);
        return res;
    }
};
