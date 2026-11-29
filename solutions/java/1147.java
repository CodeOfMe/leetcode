// 1147. Longest Chunked Palindrome Decomposition
import java.util.*;
class Solution {
    public int longestDecomposition(String S) {
        int res = 0;
        String l = "", r = ""; // 左右子串
        int n = S.length();
        for (int i = 0; i < n; i++) {
            l += S.charAt(i);                  // l += i
            r = S.charAt(n - 1 - i) + r;       // r = j + r（j 来自 reversed(S)）
            if (l.equals(r)) {                 // 找到回文分割点
                res += 1;
                l = ""; r = "";                // 清空，准备下次比较
            }
        }
        return res;
    }
}
