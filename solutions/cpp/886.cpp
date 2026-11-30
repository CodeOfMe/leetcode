// 886. Possible Bipartition
#include "common.h"
class Solution {
public:
    // group 记录节点分组，disliked 为不喜欢邻接表
    vector<int> group;
    unordered_map<int, unordered_set<int>> disliked;

    // 尝试把 node 划分到组 p，冲突返回 false（递归 merge）
    bool mergeNode(int node, int p) {
        group[node] = p;
        for (int v : disliked[node]) {
            // v 已同组，或未划分且递归划分失败
            if (group[v] == p || (group[v] == v && !mergeNode(v, -p)))
                return false;
        }
        return true;
    }

    bool possibleBipartition(int N, vector<vector<int>>& dislikes) {
        group.resize(N + 1);
        for (int i = 0; i <= N; i++) group[i] = i;
        for (auto& d : dislikes) {
            disliked[d[0]].insert(d[1]);
            disliked[d[1]].insert(d[0]);
        }
        for (int i = 1; i <= N; i++)
            if (group[i] == i && !mergeNode(i, 2001))
                return false;
        return true;
    }
};
