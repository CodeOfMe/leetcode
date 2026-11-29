// 486. Predict the Winner
#include "common.h"
class Solution {
    vector<int> nums;

    // DFS 模拟游戏：l/r 边界，p1/p2 得分，turn 是否为玩家1回合
    bool dfs(int l, int r, int p1, int p2, bool turn) {
        if (l > r) return p1 >= p2;
        if (turn) {
            // 玩家1回合：选左或右，任一能赢即可
            return dfs(l + 1, r, p1 + nums[l], p2, false) ||
                   dfs(l, r - 1, p1 + nums[r], p2, false);
        } else {
            // 玩家2回合：必须保证玩家1不能赢
            return dfs(l + 1, r, p1, p2 + nums[l], true) &&
                   dfs(l, r - 1, p1, p2 + nums[r], true);
        }
    }

public:
    bool PredictTheWinner(vector<int>& nums_) {
        nums = nums_;
        return dfs(0, (int)nums.size() - 1, 0, 0, true);
    }
};
