// 764. Largest Plus Sign
use std::collections::HashSet;

impl Solution {
    // dp[i][j][0..3] 分别是该点向上/左/下/右连续 1 的最大长度。矿点跳过。
    pub fn order_of_largest_plus_sign(n: i32, mines: Vec<Vec<i32>>) -> i32 {
        let n = n as usize;
        let mut mine_set: HashSet<usize> = HashSet::new();
        for m in &mines {
            mine_set.insert(m[0] as usize * n + m[1] as usize);
        }

        let mut dp = vec![vec![[0i32; 4]; n]; n];
        let mut res = 0;

        // 上、左方向
        for i in 0..n {
            for j in 0..n {
                if !mine_set.contains(&(i * n + j)) {
                    dp[i][j][0] = if i > 0 { dp[i - 1][j][0] + 1 } else { 1 };
                    dp[i][j][1] = if j > 0 { dp[i][j - 1][1] + 1 } else { 1 };
                }
            }
        }
        // 下、右方向，并更新结果
        for i in (0..n).rev() {
            for j in (0..n).rev() {
                if !mine_set.contains(&(i * n + j)) {
                    dp[i][j][2] = if i + 1 < n { dp[i + 1][j][2] + 1 } else { 1 };
                    dp[i][j][3] = if j + 1 < n { dp[i][j + 1][3] + 1 } else { 1 };
                    let m = dp[i][j].iter().min().unwrap();
                    if *m > res {
                        res = *m;
                    }
                }
            }
        }
        res
    }
}
