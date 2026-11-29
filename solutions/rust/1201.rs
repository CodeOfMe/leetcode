// 1201. Ugly Number III
impl Solution {
    fn gcd(a: i64, b: i64) -> i64 {
        if b == 0 { a } else { Self::gcd(b, a % b) }
    }

    // 二分查找第 n 个能被 a/b/c 任一整除的丑数
    pub fn nth_ugly_number(n: i32, a: i32, b: i32, c: i32) -> i32 {
        let (a, b, c) = (a as i64, b as i64, c as i64);
        let ab = a * b / Self::gcd(a, b);
        let ac = a * c / Self::gcd(a, c);
        let bc = b * c / Self::gcd(b, c);
        let abc = ab * c / Self::gcd(ab, c);

        let mut l: i64 = 1;
        let mut r: i64 = 2_000_000_000;
        while l < r {
            let mid = (l + r) / 2;
            let cnt = mid / a + mid / b + mid / c - mid / ab - mid / ac - mid / bc + mid / abc;
            if cnt < n as i64 {
                l = mid + 1;
            } else {
                r = mid;
            }
        }
        l as i32
    }
}
