// 446. Arithmetic Slices II - Subsequence
import java.util.*;
class Solution {
    // dp[j] 记录以 j 结尾、差值为 diff 的弱等差子序列个数（差值用 long 防溢出）
    public int numberOfArithmeticSlices(int[] A) {
        int n = A.length;
        Map<Long, Integer>[] dp = new HashMap[n];
        for (int i = 0; i < n; i++) dp[i] = new HashMap<>();
        int res = 0;
        for (int j = 0; j < n; j++) {
            for (int i = 0; i < j; i++) {
                long diff = (long) A[j] - A[i];
                int base = dp[i].getOrDefault(diff, 1);
                dp[j].merge(diff, base, Integer::sum);
                if (dp[i].containsKey(diff)) {
                    res += dp[i].get(diff);
                    dp[j].merge(diff, 1, Integer::sum);
                }
            }
        }
        return res;
    }
}
