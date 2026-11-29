// 14. Longest Common Prefix
import java.util.*;
class Solution {
    // 逐列比较：只要所有串在 j 位置存在且字符相同，前缀长度 j 就 +1
    public String longestCommonPrefix(String[] strs) {
        int j = 0, n = strs.length;
        while (n > 0) {
            boolean ok = true;
            for (int i = 1; i < n; i++) {
                if (strs[i].length() <= j || strs[i].charAt(j) != strs[i - 1].charAt(j)) { ok = false; break; }
            }
            if (!ok || strs[0].length() <= j) break;
            j++;
        }
        return j > 0 ? strs[0].substring(0, j) : "";
    }
}
