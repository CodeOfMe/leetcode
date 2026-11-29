// 166. Fraction to Recurring Decimal
import java.util.*;

class Solution {
    // 将分数转换为小数形式。用 long 防止 INT_MIN 取绝对值/相乘溢出（Python 用任意精度）。
    public String fractionToDecimal(int numerator, int denominator) {
        long n = numerator, d = denominator;
        StringBuilder sb = new StringBuilder();
        // 根据符号决定是否需要负号（用异或判断，避免 n*d 溢出）
        if ((n < 0) ^ (d < 0)) sb.append("-");
        if (n < 0) n = -n;
        if (d < 0) d = -d;

        // 整数部分
        sb.append(n / d);
        n %= d;
        if (n == 0) return sb.toString();

        // 小数部分
        sb.append(".");

        // 记录出现循环的余数及其在 sb 中的位置（对应 Python 的 dict）
        Map<Long, Integer> mp = new HashMap<>();
        mp.put(n, sb.length());
        while (n != 0) {
            n *= 10;
            sb.append((char) ('0' + n / d));
            n %= d;
            if (mp.containsKey(n)) {
                // 再次出现相同余数，进入循环：在 mp.get(n) 处插入 '('，末尾加 ')'
                int pos = mp.get(n);
                sb.insert(pos, "(");
                sb.append(")");
                break;
            }
            mp.put(n, sb.length());
        }
        return sb.toString();
    }
}
