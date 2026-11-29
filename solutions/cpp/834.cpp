// 834. Sum of Distances in Tree
#include "common.h"
class Solution {
public:
    vector<vector<int>> tree;
    vector<int> res, cnt;
    vector<int> sumOfDistancesInTree(int N, vector<vector<int>>& edges) {
        tree.assign(N, {});
        res.assign(N, 0);
        cnt.assign(N, 1);
        for (auto& e : edges) { tree[e[0]].push_back(e[1]); tree[e[1]].push_back(e[0]); }
        dfs(0, -1);
        dfs2(0, -1);
        return res;
    }
    void dfs(int root, int pre) {
        for (int i : tree[root]) if (i != pre) {
            dfs(i, root);
            cnt[root] += cnt[i];
            res[root] += res[i] + cnt[i];
        }
    }
    void dfs2(int root, int pre) {
        for (int i : tree[root]) if (i != pre) {
            res[i] = res[root] - cnt[i] + (int)tree.size() - cnt[i];
            dfs2(i, root);
        }
    }
};
