// 1208. Get Equal Substrings Within Budget
import java.util.*;
class Solution {
    // 滑动窗口：在总花费不超过 mx 的前提下，求最长子串长度
    public int equalSubstring(String s, String t, int mx) {
        int n = s.length();
        int i = 0, j = 0;
        for (j = 0; j < n; j++) {
            mx -= Math.abs(s.charAt(j) - t.charAt(j));
            if (mx < 0) {
                // 预算不足，缩小左边界并恢复对应消耗
                mx += Math.abs(s.charAt(i) - t.charAt(i));
                i++;
            }
        }
        return j - i + 1;
    }
}
