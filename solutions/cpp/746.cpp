// 746. Min Cost Climbing Stairs
#include "common.h"
class Solution {
public:
    int minCostClimbingStairs(vector<int>& cost) {
        // 动态规划：从第三个台阶起，cost[i] 累加到达该台阶的最小代价（原地更新省空间）
        for (int i = 2; i < (int)cost.size(); i++)
            cost[i] += min(cost[i - 1], cost[i - 2]);
        // 返回倒数两个台阶的较小值
        return min(cost.back(), cost[cost.size() - 2]);
    }
};
