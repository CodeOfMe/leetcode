// 816. Ambiguous Coordinates
import java.util.*;
class Solution {
    // 合法整数：长度为 1，或长度大于 1 且首位不是 '0'
    private boolean properInt(String s) {
        return (s.length() > 1 && s.charAt(0) != '0') || s.length() == 1;
    }
    // 合法小数：末位不是 '.' 或 '0'，且整数部分（前 i 个字符）是合法整数
    private boolean properFloat(String s, int i) {
        char last = s.charAt(s.length() - 1);
        return last != '.' && last != '0' && properInt(s.substring(0, i));
    }

    public List<String> ambiguousCoordinates(String S) {
        String s = S.substring(1, S.length() - 1); // 去掉首尾括号
        Set<String> res = new HashSet<>();
        for (int i = 0; i < s.length(); i++) {
            String n1 = s.substring(0, i + 1);
            String n2 = s.substring(i + 1);
            boolean p1 = properInt(n1), p2 = properInt(n2);
            if (p1 && p2) res.add("(" + n1 + ", " + n2 + ")");
            for (int j = 0; j < n1.length(); j++) {
                for (int k = 0; k < n2.length(); k++) {
                    String n1f = n1.substring(0, j + 1) + "." + n1.substring(j + 1);
                    String n2f = n2.substring(0, k + 1) + "." + n2.substring(k + 1);
                    boolean p1f = properFloat(n1f, j + 1);
                    boolean p2f = properFloat(n2f, k + 1);
                    if (p1f && p2f) res.add("(" + n1f + ", " + n2f + ")");
                    if (p1f && p2)  res.add("(" + n1f + ", " + n2 + ")");
                    if (p1 && p2f)  res.add("(" + n1 + ", " + n2f + ")");
                }
            }
        }
        return new ArrayList<>(res);
    }
}
