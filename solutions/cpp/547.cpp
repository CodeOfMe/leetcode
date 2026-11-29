// 547. Number of Provinces
#include "common.h"
class Solution {
public:
    // 忠实移植 Python：用矩阵对角线 m[i][i] 当"是否已访问"标记，深度优先探索朋友圈。
    vector<vector<int>>* g_m;
    int g_n;

    void explore(int i) {
        (*g_m)[i][i] = 0;                 // 标记当前节点已访问
        for (int j = 0; j < g_n; j++) {
            if (i != j && (*g_m)[i][j] == (*g_m)[j][j] && (*g_m)[j][j] == 1)
                explore(j);
        }
    }

    int findCircleNum(vector<vector<int>>& isConnected) {
        g_m = &isConnected;
        g_n = isConnected.size();
        int res = 0;
        for (int i = 0; i < g_n; i++) {
            if ((*g_m)[i][i] == 1) {
                explore(i);
                res++;
            }
        }
        return res;
    }
};
