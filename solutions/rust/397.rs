// 397. Integer Replacement
impl Solution {
    // 输入整数 n，返回把它变成 1 所需的最少操作次数。
    // 偶数除以 2；奇数分别尝试 n+1 与 n-1，取较小的操作次数再加 1。
    // n = 2^31 - 1 时 n+1 会溢出 i32（Python 是任意精度整数），内部用 i64。
    fn helper(n: i64) -> i32 {
        if n == 1 {
            return 0;
        }
        if n % 2 == 0 {
            return Self::helper(n / 2) + 1;
        }
        std::cmp::min(Self::helper(n + 1), Self::helper(n - 1)) + 1
    }

    pub fn integer_replacement(n: i32) -> i32 {
        Self::helper(n as i64)
    }
}
