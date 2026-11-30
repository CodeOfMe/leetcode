// 974. Subarray Sums Divisible by K
impl Solution {
    pub fn subarrays_div_by_k(a: Vec<i32>, k: i32) -> i32 {
        // 前缀和取模计数，注意把负余数调整成非负以对齐 Python。
        let mut cnt = vec![0i64; k as usize];
        let mut res: i64 = 0;
        let mut sm: i64 = 0;
        cnt[0] = 1;
        for &x in &a {
            sm = (sm + x as i64) % k as i64;
            if sm < 0 {
                sm += k as i64;
            }
            let s = sm as usize;
            cnt[s] += 1;
            res += cnt[s] - 1;
        }
        res as i32
    }
}
