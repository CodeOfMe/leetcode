// 87. Scramble String
import java.util.*;
class Solution {
    // 判断 s1、s2 是否为扰动（搅乱）字符串
    public boolean isScramble(String s1, String s2) {
        int n = s1.length(), m = s2.length();
        if (n != m) return false;
        return scramble(s1, s2);
    }

    private boolean scramble(String s1, String s2) {
        int n = s1.length();
        if (n == 0) return true;
        if (n == 1) return s1.charAt(0) == s2.charAt(0);
        if (s1.equals(s2)) return true;

        // 字符频次相同（等价于排序后相等），否则不可能是扰动串
        int[] cnt = new int[256];
        for (int i = 0; i < n; i++) {
            cnt[s1.charAt(i)]++;
            cnt[s2.charAt(i)]--;
        }
        for (int c = 0; c < 256; c++)
            if (cnt[c] != 0) return false;

        for (int i = 1; i < n; i++) {
            // 不交换：s1 前 i 对 s2 前 i，后段对后段
            if (scramble(s1.substring(0, i), s2.substring(0, i))
                    && scramble(s1.substring(i), s2.substring(i)))
                return true;
            // 交换：s1 前 i 对 s2 后 i，s1 后段对 s2 前段
            if (scramble(s1.substring(0, i), s2.substring(n - i))
                    && scramble(s1.substring(i), s2.substring(0, n - i)))
                return true;
        }
        return false;
    }
}
