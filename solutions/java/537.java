// 537. Complex Number Multiplication
import java.util.*;
class Solution {
    // 解析形如 "2+3i" 的复数：去末尾 'i'，按 '+' 分割取实部与虚部（虚部可带负号）。
    int[] parse(String s) {
        String t = s.substring(0, s.length() - 1);
        int pos = t.indexOf('+');
        int re = Integer.parseInt(t.substring(0, pos));
        int im = Integer.parseInt(t.substring(pos + 1));
        return new int[]{re, im};
    }

    public String complexNumberMultiply(String num1, String num2) {
        int[] a = parse(num1);
        int[] b = parse(num2);
        int real = a[0] * b[0] - a[1] * b[1];
        int imag = a[0] * b[1] + b[0] * a[1];
        return real + "+" + imag + "i";
    }
}
