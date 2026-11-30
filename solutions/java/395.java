// 395. Longest Substring with At Least K Repeating Characters
import java.util.*;
class Solution {
    public int longestSubstring(String s, int k) {
        return solve(s, 0, s.length(), k);
    }

    // 递归实现：在子串 [lo, hi) 上求满足条件的最长子串长度
    private int solve(String s, int lo, int hi, int k) {
        int len = hi - lo;
        // 统计每个字符在当前子串中的出现次数
        int[] count = new int[26];
        for (int i = lo; i < hi; i++) count[s.charAt(i) - 'a']++;

        // 获取所有出现次数小于 k 的字符的位置索引，包括首尾位置
        List<Integer> br = new ArrayList<>();
        br.add(lo - 1);
        for (int i = lo; i < hi; i++) {
            if (count[s.charAt(i) - 'a'] < k) br.add(i);
        }
        br.add(hi);

        // 如果分割后的子串只有一个，则返回原字符串长度；
        // 否则递归计算每个子串的最大满足条件的长度并取最大值
        if (br.size() == 2) return len;
        int best = 0;
        for (int i = 1; i < br.size(); i++) {
            best = Math.max(best, solve(s, br.get(i - 1) + 1, br.get(i), k));
        }
        return best;
    }
}
