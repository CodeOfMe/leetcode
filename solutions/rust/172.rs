// 172. Factorial Trailing Zeroes
impl Solution {
    // 计算 n! 的末尾零个数，递归：n/5 + (n/5)! 的末尾零
    pub fn trailing_zeroes(n: i32) -> i32 {
        if n == 0 {
            0
        } else {
            n / 5 + Self::trailing_zeroes(n / 5)
        }
    }
}
