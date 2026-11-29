// 486. Predict the Winner
import java.util.*;
class Solution {
    int[] nums;

    // DFS 模拟游戏：l/r 边界，p1/p2 得分，turn 是否为玩家1回合
    boolean dfs(int l, int r, int p1, int p2, boolean turn) {
        if (l > r) return p1 >= p2;
        if (turn) {
            // 玩家1回合：选左或右，任一能赢即可
            return dfs(l + 1, r, p1 + nums[l], p2, false) || dfs(l, r - 1, p1 + nums[r], p2, false);
        }
        // 玩家2回合：必须保证玩家1不能赢
        return dfs(l + 1, r, p1, p2 + nums[l], true) && dfs(l, r - 1, p1, p2 + nums[r], true);
    }

    public boolean PredictTheWinner(int[] nums) {
        this.nums = nums;
        return dfs(0, nums.length - 1, 0, 0, true);
    }
}
