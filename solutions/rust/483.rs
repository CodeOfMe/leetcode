// 483. Smallest Good Base
impl Solution {
    fn ipow(base: i64, exp: i64) -> i64 {
        let mut r = 1i64;
        for _ in 0..exp {
            r *= base;
        }
        r
    }

    // 对 m 从 log2(n) 递减，k = floor(n^(1/m))，检查等比求和 (k^(m+1)-1)/(k-1) 是否等于 n
    pub fn smallest_good_base(n: String) -> String {
        let nn: i64 = n.parse().unwrap();
        let maxm = (nn as f64).ln() / (2.0f64).ln();
        let maxm = maxm as i64;
        let mut m = maxm;
        while m >= 2 {
            let k = (nn as f64).powf(1.0 / m as f64) as i64;
            if k >= 2 {
                // 校正浮点误差：尝试 k-1, k, k+1
                for kk in (k - 1)..=(k + 1) {
                    if kk < 2 {
                        continue;
                    }
                    let num = Self::ipow(kk, m + 1) - 1;
                    let den = kk - 1;
                    if den > 0 && num % den == 0 && num / den == nn {
                        return kk.to_string();
                    }
                }
            }
            m -= 1;
        }
        (nn - 1).to_string()
    }
}
