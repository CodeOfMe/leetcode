// 906. Super Palindromes
import java.util.*;
class Solution {
    // 判断 v 的十进制表示是否为回文
    static boolean isPal(long v) {
        String s = Long.toString(v);
        int i = 0, j = s.length() - 1;
        while (i < j) {
            if (s.charAt(i++) != s.charAt(j--)) return false;
        }
        return true;
    }

    // 由根 i 构造回文：odd=false 得 x + reverse(x)；odd=true 得 x + reverse(x 去掉末位)
    static long buildPal(long i, boolean odd) {
        String x = Long.toString(i);
        StringBuilder out = new StringBuilder(x);
        int start = odd ? x.length() - 2 : x.length() - 1;
        for (int t = start; t >= 0; t--) out.append(x.charAt(t));
        return Long.parseLong(out.toString());
    }

    public int superpalindromesInRange(String left, String right) {
        long L = Long.parseLong(left);
        long R = Long.parseLong(right);

        // 计算左右边界的平方根并取整
        long leftSqrt = (long) Math.floor(Math.sqrt((double) L));
        long rightSqrt = (long) Math.ceil(Math.sqrt((double) R));

        // 根据平方根的位数与奇偶性，确定回文根的位数范围
        int n1 = Long.toString(leftSqrt).length();
        int n2 = Long.toString(rightSqrt).length();
        n1 = (n1 % 2 == 0) ? n1 / 2 : n1 / 2 + 1;
        n2 = (n2 % 2 == 0) ? n2 / 2 : n2 / 2 + 1;

        // 回文根的起始与结束值：start = 10^(n1-1)，end = 10^n2
        long start = 1; for (int t = 0; t < n1 - 1; t++) start *= 10;
        long end = 1;   for (int t = 0; t < n2; t++) end *= 10;

        int ans = 0;
        for (long i = start; i < end; i++) {
            String x = Long.toString(i);
            long num1 = buildPal(i, false);
            long num2 = (x.length() % 2 == 1) ? buildPal(i, true) : 0;
            long[] nums = {num1, num2};
            for (long num : nums) {
                if (num == 0) continue;
                // num > 1e9 时 num*num > 1e18 >= R，必不落在 [L,R]，跳过避免溢出
                if (num > 1000000000L) continue;
                long cand = num * num;
                if (L <= cand && cand <= R && isPal(cand)) ans++;
            }
        }
        return ans;
    }
}
