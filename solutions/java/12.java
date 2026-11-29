// 12. Integer to Roman
import java.util.*;
class Solution {
    // 按 Python 题解思路：逐位（千/百/十/个）拼接，用「末两位」判断处理特殊组合
    private void rep(StringBuilder sb, char c, int k) {   // rep: 追加 k 个字符 c
        for (int i = 0; i < k; i++) sb.append(c);
    }
    private boolean tailIs(StringBuilder sb, String eq) { // tailIs: 末尾两位是否等于给定串
        int n = sb.length();
        return n >= 2 && sb.substring(n - 2).equals(eq);
    }

    public String intToRoman(int num) {
        StringBuilder sb = new StringBuilder();
        rep(sb, 'M', num / 1000);                                       // 千位
        if (num % 1000 >= 900) sb.append("CM"); else rep(sb, 'D', (num % 1000) / 500);
        if (num % 500 >= 400 && !tailIs(sb, "CM")) sb.append("CD"); else rep(sb, 'C', (num % 500) / 100);
        if (num % 100 >= 90) sb.append("XC"); else rep(sb, 'L', (num % 100) / 50);
        if (num % 50 >= 40 && !tailIs(sb, "XC")) sb.append("XL"); else rep(sb, 'X', (num % 50) / 10);
        if (num % 10 >= 9) sb.append("IX"); else rep(sb, 'V', (num % 10) / 5);
        if (num % 5 >= 4 && !tailIs(sb, "IX")) sb.append("IV"); else rep(sb, 'I', num % 5);
        return sb.toString();
    }
}
