// 960. Delete Columns to Make Sorted III
impl Solution {
    pub fn min_deletion_size(a: Vec<String>) -> i32 {
        let m = a.len();
        let n = a[0].len();
        let mut dp = vec![1i32; n];            // 每列至少保留 1
        // 求可保留列的最长递增子序列（列间逐行非降）
        for j in 1..n {
            for i in 0..j {
                let mut ok = true;
                for k in 0..m {
                    if a[k].as_bytes()[i] > a[k].as_bytes()[j] { ok = false; break; }
                }
                if ok && dp[i] + 1 > dp[j] { dp[j] = dp[i] + 1; }
            }
        }
        let mx = *dp.iter().max().unwrap();
        (n as i32) - mx
    }
}
