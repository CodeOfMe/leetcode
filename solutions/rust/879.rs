// 879. Profitable Schemes
impl Solution {
    // 动态规划：dp[i][j] 表示利润恰好达到（封顶到 P）为 i、人数为 j 的方案数。
    // 起始状态 dp[0][0] = 1（不选任何团队）。逐团队逆序更新，避免重复使用同一团队。
    // 由于方案数可能很大，这里在每次累加时取模，与 Python 末尾取模结果等价。
    pub fn profitable_schemes(g: i32, p_target: i32, group: Vec<i32>, profit: Vec<i32>) -> i32 {
        const MOD: i64 = 1_000_000_007;
        let g = g as usize;
        let p = p_target as usize;

        // dp[(P+1)][(G+1)]，起始状态：无团队时利润为 0 且人数为 0 的情况只有一种方案
        let mut dp = vec![vec![0i64; g + 1]; p + 1];
        dp[0][0] = 1;

        for t in 0..profit.len() {
            let pr = profit[t] as usize;
            let gr = group[t] as usize;
            // 利润从 P 到 0 逆序遍历，确保已计算过的状态可用
            for i in (0..=p).rev() {
                // 人数从 G-g 到 0 逆序遍历，保证数据正确更新
                if gr > g {
                    continue;
                }
                for j in (0..=(g - gr)).rev() {
                    let ni = (i + pr).min(p); // min(i + p, P)
                    dp[ni][j + gr] = (dp[ni][j + gr] + dp[i][j]) % MOD;
                }
            }
        }

        // 返回满足条件的所有方案总数取模
        let mut ans = 0i64;
        for j in 0..=g {
            ans += dp[p][j];
        }
        (ans % MOD) as i32
    }
}
