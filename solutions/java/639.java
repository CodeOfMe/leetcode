// 639. Decode Ways II
import java.util.*;

class Solution {
    final long MOD = 1000000007L;

    // 计算字符串 s 的数字解码方式数量（'*' 代表 1-9），结果对 1e9+7 取模
    public int numDecodings(String s) {
        // 第一个字符为 '0' 无法解码
        if (s.charAt(0) == '0') return 0;

        long dp1 = 1, dp2 = 1;
        if (s.charAt(0) == '*') dp2 = 9;   // '*' 代表 1-9 共 9 种

        for (int i = 1; i < s.length(); i++) {
            // 当前两字符组合的两位数值（仅当前一字符为数字时有效）
            int couple = 0;
            if (s.charAt(i - 1) >= '0' && s.charAt(i - 1) <= '9')
                couple = (s.charAt(i - 1) - '0') * 10 + (s.charAt(i) - '0');
            long newDp1 = dp2;

            if (s.charAt(i) == '0') {
                // 前一字符为 '0' 或 >= '3' 时无法组成合法两位
                if (s.charAt(i - 1) == '0' || s.charAt(i - 1) >= '3') return 0;
                dp2 = (s.charAt(i - 1) == '*') ? (2 * dp1) % MOD : dp1 % MOD;
            } else if (s.charAt(i) == '*') {
                dp2 = dp2 * 9 % MOD;                                // 单独解码 9 种
                if (s.charAt(i - 1) == '2') dp2 = (dp2 + 6 * dp1) % MOD;        // 20-26
                else if (s.charAt(i - 1) == '1') dp2 = (dp2 + 9 * dp1) % MOD;   // 10-19
                else if (s.charAt(i - 1) == '*') dp2 = (dp2 + 15 * dp1) % MOD;  // 组合 15 种
            } else if (couple >= 10 && couple <= 26) {
                dp2 = (dp2 + dp1) % MOD;
            } else if (s.charAt(i - 1) == '*' && s.charAt(i) <= '6') {
                dp2 = (dp2 + 2 * dp1) % MOD;                        // 1x 与 2x
            } else {
                dp2 = (dp2 + dp1) % MOD;
            }
            dp1 = newDp1;
        }
        return (int)(dp2 % MOD);
    }
}
