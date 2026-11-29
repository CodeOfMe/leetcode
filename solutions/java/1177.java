// 1177. Can Make Palindrome from Substring
import java.util.*;
class Solution {
    // 前缀异或掩码，奇数个数 - 2*k <= 1 时可变成回文，与 Python 版一致
    public List<Boolean> canMakePaliQueries(String s, int[][] queries) {
        int n = s.length();
        int[] pref = new int[n + 1];
        for (int i = 0; i < n; i++)
            pref[i + 1] = pref[i] ^ (1 << (s.charAt(i) - 'a'));
        List<Boolean> res = new ArrayList<>();
        for (int[] q : queries) {
            int i = q[0], j = q[1], k = q[2];
            int odd = Integer.bitCount(pref[i] ^ pref[j + 1]);
            res.add(odd - k * 2 <= 1);
        }
        return res;
    }
}
