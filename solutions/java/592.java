// 592. Fraction Addition
import java.util.*;

class Solution {
    private long gcd(long a, long b) {
        a = Math.abs(a);
        b = Math.abs(b);
        while (b != 0) { long t = a % b; a = b; b = t; }
        return a;
    }

    private long lcm(long x, long y) {
        if (x == 0 || y == 0) return 0;
        long v = x / gcd(x, y);
        if (v < 0) v = -v;
        return v * y;
    }

    // 解析字符串中的一个分数片段
    private long[] calc(String e, int i) {
        int n = e.length();
        int l = i - 1, r = i + 1;
        while (l > 0 && Character.isDigit(e.charAt(l - 1))) l -= 1;
        while (r < n - 1 && Character.isDigit(e.charAt(r + 1))) r += 1;
        long num = Long.parseLong(e.substring(l, i));
        if (l > 0 && e.charAt(l - 1) == '-') num = -num;
        long den = Long.parseLong(e.substring(i + 1, r + 1));
        return new long[]{num, den};
    }

    public String fractionAddition(String expression) {
        long num = 0, den = 1;
        boolean started = false;
        for (int i = 0; i < expression.length(); i++) {
            if (expression.charAt(i) == '/') {
                long[] lr = calc(expression, i);
                long l2 = lr[0], d2 = lr[1];
                if (!started) {
                    num = l2; den = d2; started = true;
                } else {
                    long newD = lcm(den, d2);
                    long newN = num * (newD / den) + l2 * (newD / d2);
                    if (newN != 0) {
                        long g = gcd(newD, newN);
                        num = newN / g;
                        den = newD / g;
                    } else {
                        num = 0; den = 1;
                    }
                }
            }
        }
        return num + "/" + den;
    }
}
