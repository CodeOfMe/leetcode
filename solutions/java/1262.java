// 1262. Greatest Sum Divisible by Three
import java.util.*;
class Solution {
    // dp[i] 为当前选取若干数之和 mod 3 == i 的最大和；逐数转移
    public int maxSumDivThree(int[] nums) {
        final int NEG = -1000000000;
        int[] dp = {0, NEG, NEG};
        for (int num : nums) {
            int[] ndp = dp.clone();
            for (int i = 0; i < 3; i++) {
                int prev = dp[((i - num) % 3 + 3) % 3];
                ndp[i] = Math.max(dp[i], prev + num);
            }
            dp = ndp;
        }
        return dp[0];
    }
}
