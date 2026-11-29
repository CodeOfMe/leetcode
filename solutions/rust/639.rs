// 639. 解码方法 II
impl Solution {
    const MOD: i64 = 1000000007;

    // 计算字符串 s 的数字解码方式数量（'*' 代表 1-9），结果对 1e9+7 取模
    pub fn num_decodings(s: String) -> i32 {
        let b = s.as_bytes();
        // 第一个字符为 '0' 无法解码
        if b[0] == b'0' {
            return 0;
        }

        let mut dp1: i64 = 1;
        let mut dp2: i64 = 1;
        if b[0] == b'*' {
            dp2 = 9; // '*' 代表 1-9 共 9 种
        }

        for i in 1..b.len() {
            // 当前两字符组合的两位数值（仅当前一字符为数字时有效）
            let mut couple = 0;
            if b[i - 1] >= b'0' && b[i - 1] <= b'9' {
                couple = (b[i - 1] - b'0') as i32 * 10 + (b[i] - b'0') as i32;
            }
            let new_dp1 = dp2;

            if b[i] == b'0' {
                // 前一字符为 '0' 或 >= '3' 时无法组成合法两位
                if b[i - 1] == b'0' || b[i - 1] >= b'3' {
                    return 0;
                }
                dp2 = if b[i - 1] == b'*' { (2 * dp1) % Self::MOD } else { dp1 % Self::MOD };
            } else if b[i] == b'*' {
                dp2 = dp2 * 9 % Self::MOD; // 单独解码 9 种
                if b[i - 1] == b'2' {
                    dp2 = (dp2 + 6 * dp1) % Self::MOD; // 20-26
                } else if b[i - 1] == b'1' {
                    dp2 = (dp2 + 9 * dp1) % Self::MOD; // 10-19
                } else if b[i - 1] == b'*' {
                    dp2 = (dp2 + 15 * dp1) % Self::MOD; // 组合 15 种
                }
            } else if couple >= 10 && couple <= 26 {
                dp2 = (dp2 + dp1) % Self::MOD;
            } else if b[i - 1] == b'*' && b[i] <= b'6' {
                dp2 = (dp2 + 2 * dp1) % Self::MOD; // 1x 与 2x
            } else {
                dp2 = (dp2 + dp1) % Self::MOD;
            }
            dp1 = new_dp1;
        }
        (dp2 % Self::MOD) as i32
    }
}
