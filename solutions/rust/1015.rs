// 1015. Smallest Integer Divisible by K
impl Solution {
    // 找最短全 1 序列使其能被 K 整除。
    // Python 用 used 集合检测环；这里用鸽笼原理等价改写：
    // 余数在 [0,K) 内，若中途重复则永不归零，跑满 K 步未归零即返回 -1。
    pub fn smallest_repunit_div_by_k(k: i32) -> i32 {
        let mut m = 1 % k;
        let mut cnt = 1i32;
        while m != 0 && cnt <= k {
            // m*10+1 在 k 接近 1e9 时会超出 i32，用 i64 承接
            m = ((m as i64 * 10 + 1) % k as i64) as i32;
            cnt += 1;
        }
        if m == 0 {
            cnt
        } else {
            -1
        }
    }
}
