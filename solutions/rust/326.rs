// 326. 3 的幂
impl Solution {
    // 判断一个数是否是 3 的幂次方
    pub fn is_power_of_three(n: i32) -> bool {
        let mut i: i64 = 1;
        // 循环计算 3 的幂次，直到 i >= n（用 i64 防止溢出）
        while i < n as i64 {
            i *= 3;
        }
        // 检查最终结果是否等于 n
        i == n as i64
    }
}
