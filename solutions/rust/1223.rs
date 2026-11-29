// 1223. Dice Roll Simulation
impl Solution {
    // n: 模拟投掷的次数；rollmax: 每个面最多能连续出现的次数
    // 返回 n 次投掷后所有合法序列数量，对 10^9 + 7 取模。
    // Python 用大整数最后取模，这里对每步取模，模运算下结果一致。
    pub fn die_simulator(n: i32, rollmax: Vec<i32>) -> i32 {
        let mod: i64 = 1_000_000_007;
        let n = n as usize;
        let kmax = *rollmax.iter().max().unwrap() as usize; // 骰子最大点数

        // dp[i][j][k]：第 i 次投掷（0 起）后，最后一面为 j、该面连续出现 k+1 次的序列数
        let mut dp = vec![vec![vec![0i64; kmax]; 6]; n];

        // 初始化基础状态：第一次投掷每个面出现一次的情况各有一种
        for j in 0..6 {
            dp[0][j][0] = 1;
        }

        // 动态规划填表过程
        for i in 1..n {
            for j in 0..6 {
                // 上一次投掷为不同面：连续次数为 0
                let mut s: i64 = 0;
                for t in 0..6 {
                    if t == j { continue; }
                    for k in 0..(rollmax[t] as usize) {
                        s = (s + dp[i - 1][t][k]) % mod;
                    }
                }
                dp[i][j][0] = (dp[i][j][0] + s) % mod;

                // 上一次投掷为相同面：连续次数 +1
                for k in 1..(rollmax[j] as usize) {
                    dp[i][j][k] = dp[i - 1][j][k - 1] % mod;
                }
            }
        }

        // 结果计算：所有可能组合数量求和对 10^9 + 7 取模
        let mut res: i64 = 0;
        for j in 0..6 {
            for k in 0..kmax {
                res = (res + dp[n - 1][j][k]) % mod;
            }
        }
        res as i32
    }
}
