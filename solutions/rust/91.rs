// 91. Decode Ways
impl Solution {
    // 计算字符串 s 有多少种解码方法：'1'~'9' 解码为单字母，'10'~'26' 解码为双字母
    pub fn num_decodings(s: String) -> i32 {
        let b = s.as_bytes();
        let n = b.len();
        if n == 0 {
            return 0;
        }
        // 首字符是 '0' 无法解码
        if b[0] == b'0' {
            return 0;
        }

        let (mut dp1, mut dp2) = (1i32, 1i32); // dp2 表示当前位的解码数
        for i in 1..n {
            let cur = b[i];
            let prev = b[i - 1];
            if cur == b'0' && (prev == b'0' || prev >= b'3') {
                return 0; // 当前是 '0' 且前一字符非 '1'/'2'，无法解码
            }

            // 判断两步组合 "10"~"26" 是否合法
            let two = (prev - b'0') as i32 * 10 + (cur - b'0') as i32;
            let (ndp1, ndp2) = if cur == b'0' {
                (dp2, dp1)
            } else if two >= 10 && two <= 26 {
                (dp2, dp2 + dp1)
            } else {
                (dp2, dp2)
            };
            dp1 = ndp1;
            dp2 = ndp2;
        }

        dp2
    }
}
