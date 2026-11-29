// 91. Decode Ways
#include "common.h"
class Solution {
public:
    // 计算字符串 s 有多少种解码方法：'1'~'9' 单字母，'10'~'26' 双字母
    int numDecodings(string s) {
        int n = (int)s.size();
        if (n == 0) return 0;
        if (s[0] == '0') return 0; // 首字符是 '0' 无法解码

        int dp1 = 1, dp2 = 1; // dp2 表示当前位的解码数
        for (int i = 1; i < n; i++) {
            if (s[i] == '0' && (s[i - 1] == '0' || s[i - 1] >= '3'))
                return 0; // 当前是 '0' 且前一字符非 '1'/'2'，无法解码

            // 两步组合是否在 "10"~"26"（等价于 Python 的切片字符串比较）
            int two = (s[i - 1] - '0') * 10 + (s[i] - '0');
            int ndp1, ndp2;
            if (s[i] == '0') {
                ndp1 = dp2;     ndp2 = dp1;        // [dp2, dp1]
            } else if (two >= 10 && two <= 26) {
                ndp1 = dp2;     ndp2 = dp2 + dp1;  // [dp2, dp2 + dp1]
            } else {
                ndp1 = dp2;     ndp2 = dp2;        // [dp2, dp2]
            }
            dp1 = ndp1; dp2 = ndp2;
        }
        return dp2;
    }
};
