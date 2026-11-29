// 482. License Key Formatting
import java.util.*;
class Solution {
    // 去掉 '-'，转大写并反转，再每 K 个字符插入 '-'，最后再反转回来
    public String licenseKeyFormatting(String S, int K) {
        StringBuilder t = new StringBuilder();
        for (char c : S.toCharArray()) {
            if (c != '-') {
                if (c >= 'a' && c <= 'z') c = (char)(c - 'a' + 'A');
                t.append(c);
            }
        }
        String rev = t.reverse().toString(); // 对应 Python 的 [::-1]
        StringBuilder out = new StringBuilder();
        for (int i = 0; i < rev.length(); i += K) {
            if (i != 0) out.append('-');
            int end = Math.min(i + K, rev.length());
            out.append(rev, i, end);
        }
        return out.reverse().toString();
    }
}
