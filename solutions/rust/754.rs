// 754. Reach a Number
impl Solution {
    pub fn reach_number(target: i32) -> i32 {
        // 贪心：每次多走一步 step，pos 累加 step。当 pos >= target 且 (pos-target) 为偶数时收敛。
        let target = target.abs(); // 取绝对值
        let mut pos = 0i64;
        let mut step = 0i32;
        let t = target as i64;
        while pos < t || (pos - t) % 2 != 0 {
            step += 1;
            pos += step as i64;
        }
        step
    }
}
