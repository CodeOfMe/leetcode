// 789. Escape The Ghosts
#include "common.h"
class Solution {
public:
    // 你能比所有幽灵更快到达目标则成功逃脱
    bool escapeGhosts(vector<vector<int>>& ghosts, vector<int>& target) {
        int d = abs(target[0]) + abs(target[1]);   // 起点(原点)到目标的曼哈顿距离
        for (auto& g : ghosts) {
            // 任一幽灵能在你之前或同时到达目标，则失败
            if (abs(g[0] - target[0]) + abs(g[1] - target[1]) <= d) return false;
        }
        return true;
    }
};
