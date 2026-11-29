// 639. Decode Ways II
#include "common.h"

class Solution {
    const long long MOD = 1000000007LL;
public:
    // 计算字符串 s 的数字解码方式数量（'*' 代表 1-9），结果对 1e9+7 取模
    int numDecodings(string s) {
        // 第一个字符为 '0' 无法解码
        if (s[0] == '0') return 0;

        long long dp1 = 1, dp2 = 1;
        if (s[0] == '*') dp2 = 9;   // '*' 代表 1-9 共 9 种

        for (int i = 1; i < (int)s.size(); i++) {
            // 当前两字符组合的两位数值（仅当前一字符为数字时有效）
            int couple = 0;
            if (s[i - 1] >= '0' && s[i - 1] <= '9')
                couple = (s[i - 1] - '0') * 10 + (s[i] - '0');
            long long newDp1 = dp2;

            if (s[i] == '0') {
                if (s[i - 1] == '0' || s[i - 1] >= '3') return 0;
                dp2 = (s[i - 1] == '*') ? (2 * dp1) % MOD : dp1 % MOD;
            } else if (s[i] == '*') {
                dp2 = dp2 * 9 % MOD;                            // 单独解码 9 种
                if (s[i - 1] == '2') dp2 = (dp2 + 6 * dp1) % MOD;     // 20-26
                else if (s[i - 1] == '1') dp2 = (dp2 + 9 * dp1) % MOD; // 10-19
                else if (s[i - 1] == '*') dp2 = (dp2 + 15 * dp1) % MOD; // 组合 15 种
            } else if (couple >= 10 && couple <= 26) {
                dp2 = (dp2 + dp1) % MOD;
            } else if (s[i - 1] == '*' && s[i] <= '6') {
                dp2 = (dp2 + 2 * dp1) % MOD;                    // 1x 与 2x
            } else {
                dp2 = (dp2 + dp1) % MOD;
            }
            dp1 = newDp1;
        }
        return (int)(dp2 % MOD);
    }
};
