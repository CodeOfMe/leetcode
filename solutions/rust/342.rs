// 342. Power of Four
impl Solution {
    // 判断给定整数是否是 4 的幂
    pub fn is_power_of_four(num: i32) -> bool {
        if num < 0 {
            return false; // 小于 0 直接返回 false
        }

        let mut i: i64 = 1; // 从 1 开始，因为 4 的幂至少从 1 起
        while i < num as i64 {
            i *= 4; // 逐步乘以 4
        }
        i == num as i64 // 最终相等则为 4 的幂
    }
}
