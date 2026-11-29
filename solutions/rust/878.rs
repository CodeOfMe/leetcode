// 878. Nth Magical Number
impl Solution {
    fn gcd(a: i64, b: i64) -> i64 {
        let mut a = a;
        let mut b = b;
        while b != 0 {
            let t = a % b;
            a = b;
            b = t;
        }
        a
    }

    // num 中 A 或 B 的倍数个数（容斥，减去 lcm 的倍数）
    fn count(num: i64, a: i64, b: i64, c: i64) -> i64 {
        num / a + num / b - num / c
    }

    pub fn nth_magical_number(n: i32, a: i32, b: i32) -> i32 {
        let n = n as i64;
        let (a, b) = (a as i64, b as i64);
        let c = a * b / Self::gcd(a, b);   // 最小公倍数
        let mut l: i64 = 2;
        let mut r: i64 = i64::MAX;         // 2 ** 63 - 1
        while l < r {
            let mid = l + (r - l) / 2;     // 避免 l+r 溢出
            if Self::count(mid, a, b, c) < n {
                l = mid + 1;
            } else {
                r = mid;
            }
        }
        (l % 1_000_000_007) as i32
    }
}
