// 365. 水壶问题
impl Solution {
    // 从 min(a,b) 往下暴力找最大公约数
    fn gcd(a: i32, b: i32) -> i32 {
        let mut i = if a < b { a } else { b };
        while i >= 1 {
            if a % i == 0 && b % i == 0 {
                return i;
            }
            i -= 1;
        }
        0
    }

    pub fn can_measure_water(x: i32, y: i32, z: i32) -> bool {
        // x,y 有零时 div 记为 0
        let div = if x * y != 0 { Self::gcd(x, y) } else { 0 };
        if div != 0 {
            z % div == 0 && z <= x + y
        } else {
            z == 0
        }
    }
}
