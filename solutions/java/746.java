// 746. Min Cost Climbing Stairs
import java.util.*;
class Solution {
    public int minCostClimbingStairs(int[] cost) {
        // 动态规划：从第三个台阶起，cost[i] 累加到达该台阶的最小代价（原地更新省空间）
        for (int i = 2; i < cost.length; i++)
            cost[i] += Math.min(cost[i - 1], cost[i - 2]);
        // 返回倒数两个台阶的较小值
        return Math.min(cost[cost.length - 1], cost[cost.length - 2]);
    }
}
