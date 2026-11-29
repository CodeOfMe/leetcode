// 115. Distinct Subsequences
import java.util.*;

class Solution {
    // 统计 s 的子序列中等于 t 的个数。dp[i] 表示 t[0..i] 当前匹配方案数。
    public int numDistinct(String s, String t) {
        Set<Character> chars = new HashSet<>();
        Map<Character, List<Integer>> index = new HashMap<>();
        for (int i = 0; i < t.length(); i++) {
            char c = t.charAt(i);
            chars.add(c);
            index.computeIfAbsent(c, k -> new ArrayList<>()).add(i);
        }
        int[] dp = new int[t.length()];
        for (int k = 0; k < s.length(); k++) {
            char c = s.charAt(k);
            if (chars.contains(c)) {
                // 按索引升序更新 t 中所有等于 c 的位置
                for (int i : index.get(c))
                    dp[i] += (i > 0) ? dp[i - 1] : 1;
            }
        }
        return t.length() == 0 ? 0 : dp[t.length() - 1];
    }
}
