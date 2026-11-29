// 44. Wildcard Matching
import java.util.*;
class Solution {
    public boolean isMatch(String s, String p) {
        // 贪心双指针 + 星号回溯。'?' 匹配单个字符，'*' 匹配任意长度子串。
        int sp = 0, pp = 0, match = 0;
        int star = -1; // 记录最近一个 '*' 的位置
        while (sp < s.length()) {
            if (pp < p.length() && (s.charAt(sp) == p.charAt(pp) || p.charAt(pp) == '?')) {
                sp++; pp++;
            } else if (pp < p.length() && p.charAt(pp) == '*') {
                star = pp; match = sp; pp++;
            } else if (star != -1) {
                pp = star + 1; match++; sp = match;
            } else {
                return false;
            }
        }
        while (pp < p.length() && p.charAt(pp) == '*') pp++;
        return pp == p.length();
    }
}
