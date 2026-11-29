// 672. Bulb Switcher II
impl Solution {
    // 灯位以 2/3 为模循环，只需考虑前 3 盏灯；组合数与操作次数上界取 min。
    pub fn flip_lights(n: i32, m: i32) -> i32 {
        let n = if n < 3 { n } else { 3 };
        (1i32 << n).min(1 + m * n)
    }
}
