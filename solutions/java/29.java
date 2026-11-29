// 29. Divide Two Integers
import java.util.*;
class Solution {
    // 用二进制左移做快速减法实现除法，最后钳制到 32 位范围
    public int divide(int dividend, int divisor) {
        // 判断结果正负号
        boolean positive = (dividend < 0) == (divisor < 0);
        long a = Math.abs((long) dividend);
        long b = Math.abs((long) divisor);
        long res = 0;

        while (a >= b) {
            long temp = b, i = 1;
            // 快速减法：temp 不断左移倍增
            while (a >= temp) {
                a -= temp;
                res += i;
                i <<= 1;
                temp <<= 1;
            }
        }

        if (!positive) res = -res;

        // 钳制到 [-2^31, 2^31-1]，溢出时按 LeetCode 约定返回 Integer.MAX_VALUE
        if (res < Integer.MIN_VALUE) return Integer.MAX_VALUE;
        if (res > Integer.MAX_VALUE) return Integer.MAX_VALUE;
        return (int) res;
    }
}
