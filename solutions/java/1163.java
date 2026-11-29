// 1163. Last Substring in Lexicographical Order
import java.util.*;
class Solution {
    public String lastSubstring(String s) {
        // 忠实还原 Python：对所有后缀取字典序最大者。
        // 最大后缀首字符必为全局最大字符，只在等于该字符的位置比较后缀。
        int n = s.length();
        char maxc = s.charAt(0);
        for (int i = 1; i < n; i++) if (s.charAt(i) > maxc) maxc = s.charAt(i);
        int best = 0;
        for (int i = 1; i < n; i++) {
            if (s.charAt(i) == maxc && s.substring(i).compareTo(s.substring(best)) > 0) best = i;
        }
        return s.substring(best);
    }
}
