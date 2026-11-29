// 1027. Longest Arithmetic Subsequence
import java.util.*;
class Solution {
    // dp[j] 为 Map<diff, 以 A[j] 结尾、公差 diff 的最长等差子序列长度>（不含首项，最后 +1）
    public int longestArithSeqLength(int[] A) {
        int n = A.length;
        Map<Integer, Integer>[] dp = new HashMap[n];
        for (int i = 0; i < n; i++) dp[i] = new HashMap<>();
        int best = 0;
        for (int i = 0; i < n; i++)
            for (int j = i + 1; j < n; j++) {
                int diff = A[j] - A[i];
                int cand = dp[i].getOrDefault(diff, 0) + 1;
                dp[j].merge(diff, cand, Math::max);
                best = Math.max(best, dp[j].get(diff));
            }
        return best + 1;
    }
}
