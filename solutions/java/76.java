// 76. Minimum Window Substring
import java.util.*;
class Solution {
    // 忠实还原 Python 思路：先扩张右端直到覆盖 t 的全部不同字符，
    // 再滑动窗口收缩左端，记录最小覆盖子串。
    public String minWindow(String s, String t) {
        Map<Character, Integer> cntS = new HashMap<>();
        Map<Character, Integer> cntT = new HashMap<>();
        int n = s.length();
        for (char c : t.toCharArray()) cntT.merge(c, 1, Integer::sum);
        int distinct = cntT.size();
        int left = 0, r = -1;
        int L = 0, l = 0;
        // 扩张右端直到覆盖 t 的全部不同字符
        while (left < distinct) {
            r++;
            if (r >= n) return "";   // 超出 s 长度，返回空串
            char c = s.charAt(r);
            cntS.merge(c, 1, Integer::sum);
            if (cntT.containsKey(c) && cntS.get(c) == cntT.get(c)) left++;
        }
        int R = r;
        cntS.merge(s.charAt(r), -1, Integer::sum);
        // 滑动窗口寻找最小覆盖子串的右边界
        while (l < r && r < n) {
            cntS.merge(s.charAt(r), 1, Integer::sum);
            while (!cntT.containsKey(s.charAt(l)) || cntS.get(s.charAt(l)) > cntT.get(s.charAt(l))) {
                cntS.merge(s.charAt(l), -1, Integer::sum);
                l++;
            }
            if (r - l < R - L) { L = l; R = r; }
            r++;
        }
        return s.substring(L, R + 1);
    }
}
