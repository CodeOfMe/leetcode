// 647. Palindromic Substrings
import java.util.*;

class Solution {
    // 中心扩展法：以单字符和两字符间隙为中心向两边扩散计数
    public int countSubstrings(String s) {
        int n = s.length(), res = 0;
        for (int k = 0; k < n; k++) {
            int i = k, j = k;                 // 单字符中心
            while (i >= 0 && j < n) {
                if (s.charAt(i) == s.charAt(j)) res++;
                else break;
                i--; j++;
            }
            i = k; j = k + 1;                 // 两字符间隙中心
            while (i >= 0 && j < n) {
                if (s.charAt(i) == s.charAt(j)) res++;
                else break;
                i--; j++;
            }
        }
        return res;
    }
}
