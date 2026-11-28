// 375. Guess Number Higher or Lower II
impl Solution {
    // 区间 DP，等价于 Python 的记忆化 dfs(1, n)
    pub fn get_money_amount(n: i32) -> i32 {
        let n = n as usize;
        let mut dp = vec![vec![0i32; n + 2]; n + 2];
        for len in 2..=n {
            for l in 1..=(n - len + 1) {
                let r = l + len - 1;
                let mut best = i32::MAX;
                // 枚举猜测值，区间与 Python 的 range(l, r) 对齐（不含 r）
                for num in l..r {
                    let cost = num as i32 + dp[l][num - 1].max(dp[num + 1][r]);
                    if cost < best {
                        best = cost;
                    }
                }
                dp[l][r] = best;
            }
        }
        dp[1][n]
    }
}
