// 367. Valid Perfect Square
impl Solution {
    // 从 1 开始逐步增大 i，直到 i*i 超过 num。
    // 用 i64 计算 i*i 避免 i32 溢出。
    pub fn is_perfect_square(num: i32) -> bool {
        let mut i: i64 = 1;
        while i * i <= num as i64 {
            if i * i < num as i64 {
                i += 1;
            } else if i * i == num as i64 {
                return true; // 找到完全平方数
            }
        }
        false // 循环结束仍未找到
    }
}
