// 213. House Robber II
import java.util.*;
class Solution {
    // 动态规划计算最大抢劫金额（原地修改传入副本）
    private int dp(int[] nums) {
        int n = nums.length;
        if (n <= 2) {
            int mx = 0;
            for (int v : nums) mx = Math.max(mx, v);
            return mx; // max(nums or [0])
        }
        nums[2] += nums[0];
        for (int i = 3; i < n; i++) {
            // 当前房屋加上前两个或前三个房屋中较大的抢劫金额
            nums[i] += Math.max(nums[i - 2], nums[i - 3]);
        }
        return Math.max(nums[n - 1], nums[n - 2]);
    }

    public int rob(int[] nums) {
        if (nums.length == 1) return nums[0];
        // dp(nums[:-1]) 与 dp(nums[1:])，各自在副本上计算
        int a = dp(Arrays.copyOfRange(nums, 0, nums.length - 1));
        int b = dp(Arrays.copyOfRange(nums, 1, nums.length));
        return Math.max(a, b);
    }
}
