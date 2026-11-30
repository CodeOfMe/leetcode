// 231. Power of Two
impl Solution {
    // 逐个枚举 2 的幂，直到超过 n 为止
    pub fn is_power_of_two(n: i32) -> bool {
        let mut p: i64 = 1;
        while p <= n as i64 {
            if p == n as i64 {
                return true;
            }
            p *= 2;
        }
        false
    }
}
