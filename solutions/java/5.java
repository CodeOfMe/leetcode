// 5. Longest Palindromic Substring
import java.util.*;
class Solution {
    int[] check(String s, int l, int r) {
        // 检查并扩展回文子串的辅助函数：从 (l,r) 向两边扩张，返回半开区间
        int n = s.length();
        while (l >= 0 && r < n && s.charAt(l) == s.charAt(r)) {
            l--;
            r++;
        }
        return new int[]{l + 1, r};
    }

    public String longestPalindrome(String s) {
        int n = s.length();
        int bl = 0, br = 0, best = -1; // 最优回文的区间 [bl, br)

        // 构建所有可能的奇数长度回文子串
        for (int i = 0; i < n; i++) {
            int[] lr = check(s, i, i);
            if (lr[1] - lr[0] > best) { best = lr[1] - lr[0]; bl = lr[0]; br = lr[1]; }
        }
        // 构建所有可能的偶数长度回文子串（仅当相邻两字符相等）
        for (int i = 0; i + 1 < n; i++) {
            if (s.charAt(i) == s.charAt(i + 1)) {
                int[] lr = check(s, i, i + 1);
                if (lr[1] - lr[0] > best) { best = lr[1] - lr[0]; bl = lr[0]; br = lr[1]; }
            }
        }
        if (best < 0) return "";
        return s.substring(bl, br); // 返回最长的回文子串
    }
}
