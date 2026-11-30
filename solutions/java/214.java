// 214. Shortest Palindrome
import java.util.*;
class Solution {
    public String shortestPalindrome(String s) {
        int n = s.length();
        String pre = "";
        // Python: for i in range(1, len(s)//2 + 2)
        int maxI = n / 2 + 1;
        for (int i = 1; i <= maxI; i++) {
            int plen = Math.min(i, n); // len(s[:i]) = min(i, n)
            // s[:i][::-1][j] = s[plen-1-j]
            boolean ok;
            int pos = i - 1;
            ok = false;
            if (pos >= 0 && n - pos >= plen) {
                ok = true;
                for (int j = 0; j < plen; j++)
                    if (s.charAt(pos + j) != s.charAt(plen - 1 - j)) { ok = false; break; }
            }
            if (ok) {
                pre = revSuffix(s, 2 * i - 1);
            } else {
                ok = false;
                pos = i;
                if (n - pos >= plen) {
                    ok = true;
                    for (int j = 0; j < plen; j++)
                        if (s.charAt(pos + j) != s.charAt(plen - 1 - j)) { ok = false; break; }
                }
                if (ok) pre = revSuffix(s, 2 * i);
            }
        }
        return pre + s;
    }

    private String revSuffix(String s, int k) {
        int n = s.length();
        if (k >= n) return "";
        StringBuilder sb = new StringBuilder();
        for (int t = n - 1; t >= k; t--) sb.append(s.charAt(t));
        return sb.toString();
    }
}
