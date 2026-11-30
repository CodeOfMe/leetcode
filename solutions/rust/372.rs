// 372. Super Pow
impl Solution {
    // 计算 a 的 b 次方对 1337 取模，b 是以数字数组给出的大指数。
    // 逐位处理：result = result^10 * a^digit (mod 1337)，避免直接构造超大指数。
    fn mod_pow(base: i64, exp: i32, m: i64) -> i64 {
        let mut res = 1;
        let mut base = base.rem_euclid(m);
        let mut exp = exp;
        while exp > 0 {
            if exp & 1 == 1 {
                res = res * base % m;
            }
            base = base * base % m;
            exp >>= 1;
        }
        res
    }

    pub fn super_pow(a: i32, b: Vec<i32>) -> i32 {
        let m: i64 = 1337;
        let mut result: i64 = 1;
        for &d in &b {
            // 每读入一位数字 d：result = result^10 * a^d (mod 1337)
            result = Self::mod_pow(result, 10, m) * Self::mod_pow(a as i64, d, m) % m;
        }
        result as i32
    }
}
