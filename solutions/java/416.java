// 416. Partition Equal Subset Sum
import java.util.*;
class Solution {
    // 判断能否把 nums 分成两个和相等的子集：等价于能否选出若干数凑出总和的一半（0/1 背包）。
    public boolean canPartition(int[] nums) {
        int sm = 0;
        for (int v : nums) sm += v;
        if (sm % 2 != 0) return false;
        sm /= 2;

        boolean[] dp = new boolean[sm + 1];
        dp[0] = true;

        for (int num : nums)
            for (int j = sm; j >= num; j--)
                dp[j] = dp[j] || dp[j - num];
        return dp[sm];
    }
}
