// 1218. Longest Arithmetic Subsequence of Given Difference
import java.util.*;
class Solution {
    // dp[x] 记录以值 x 结尾的最长等差子序列长度
    public int longestSubsequence(int[] arr, int d) {
        Map<Integer, Integer> dp = new HashMap<>();
        int res = 0;
        for (int a : arr) {
            int v = Math.max(dp.getOrDefault(a, 0), dp.getOrDefault(a - d, 0) + 1);
            dp.put(a, v);
            res = Math.max(res, v);
        }
        return res;
    }
}
