// 205. Isomorphic Strings
import java.util.*;

class Solution {
    // 判断两个字符串是否同构（双向一一对应）
    public boolean isIsomorphic(String s, String t) {
        // 判断两个字符串长度是否相等
        if (s.length() != t.length()) return false;

        // 用两张映射表对应 Python 的字典 dic 与其 values
        int[] s2t = new int[256];
        int[] t2s = new int[256];
        Arrays.fill(s2t, -1);
        Arrays.fill(t2s, -1);

        for (int i = 0; i < s.length(); i++) {
            int a = s.charAt(i);
            int b = t.charAt(i);
            if (s2t[a] == -1 && t2s[b] == -1) {
                // 当前字符没有映射且目标字符未被使用，建立对应关系
                s2t[a] = b;
                t2s[b] = a;
            } else if (s2t[a] != b) {
                // 已有映射但不匹配，返回 false
                return false;
            }
        }

        return true; // 完成遍历，返回 true
    }
}
