// 1042. Flower Planting With No Adjacent
#include "common.h"

class Solution {
public:
    // 邻接表 + 贪心，每个花园取 1..4 中最小未被占用的颜色
    vector<int> gardenNoAdj(int N, vector<vector<int>>& paths) {
        vector<int> res(N, 0);
        vector<vector<int>> G(N);
        for (auto& p : paths) {
            G[p[0] - 1].push_back(p[1] - 1);
            G[p[1] - 1].push_back(p[0] - 1);
        }
        for (int i = 0; i < N; i++) {
            unordered_set<int> used;
            for (int j : G[i]) used.insert(res[j]);
            for (int c = 1; c <= 4; c++)
                if (!used.count(c)) { res[i] = c; break; }
        }
        return res;
    }
};
