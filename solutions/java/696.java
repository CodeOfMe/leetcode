// 696. Count Binary Substrings
import java.util.*;
class Solution {
    // 把字符串切成连续相同字符的段，累加相邻段长度的较小值
    public int countBinarySubstrings(String s) {
        int ans = 0, prev = 0, cur = 1;
        for (int i = 1; ; i++) {
            if (i < s.length() && s.charAt(i) == s.charAt(i - 1)) {
                cur++;
            } else {
                ans += Math.min(prev, cur);
                if (i == s.length()) break;
                prev = cur;
                cur = 1;
            }
        }
        return ans;
    }
}
