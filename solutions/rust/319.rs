// 319. Bulb Switcher
impl Solution {
    // 亮着的灯数等于 1..n 中完全平方数的个数，即 floor(sqrt(n))
    pub fn bulb_switch(n: i32) -> i32 {
        let n = n as i64;
        let mut r = (n as f64).sqrt() as i64;
        // 修正浮点误差，保证 r 是不超过 n 的最大整数平方根
        while (r + 1) * (r + 1) <= n {
            r += 1;
        }
        while r * r > n {
            r -= 1;
        }
        r as i32
    }
}
