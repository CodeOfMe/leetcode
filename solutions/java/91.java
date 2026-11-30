// 91. Decode Ways
class Solution {
    // 计算字符串 s 有多少种解码方法：'1'~'9' 解码为单字母，'10'~'26' 解码为双字母
    public int numDecodings(String s) {
        int n = s.length();
        if (n == 0) return 0;
        // 首字符是 '0' 无法解码
        if (s.charAt(0) == '0') return 0;

        int dp1 = 1, dp2 = 1; // dp2 表示当前位的解码数
        for (int i = 1; i < n; i++) {
            int ndp1, ndp2;
            char cur = s.charAt(i), prev = s.charAt(i - 1);
            if (cur == '0' && (prev == '0' || prev >= '3'))
                return 0; // 当前是 '0' 且前一字符非 '1'/'2'，无法解码

            // 判断两步组合 "10"~"26" 是否合法
            int two = (prev - '0') * 10 + (cur - '0');
            if (cur == '0') {
                ndp1 = dp2; ndp2 = dp1;
            } else if (two >= 10 && two <= 26) {
                ndp1 = dp2; ndp2 = dp2 + dp1;
            } else {
                ndp1 = dp2; ndp2 = dp2;
            }
            dp1 = ndp1; dp2 = ndp2;
        }
        return dp2;
    }
}
