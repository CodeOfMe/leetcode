// 991. Broken Calculator
impl Solution {
    pub fn broken_calc(x: i32, y: i32) -> i32 {
        // 从 Y 反向推到 X：偶数就 /2，奇数就 +1
        let (mut x, mut y) = (x, y);
        let mut res = 0;
        while x < y {
            if y % 2 == 0 {
                y /= 2;
            } else {
                y += 1;
            }
            res += 1;
        }
        // 剩余差值只能用 -1 补
        res + x - y
    }
}
