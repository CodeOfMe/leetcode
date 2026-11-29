// 1223. Dice Roll Simulation
package sol

// dieSimulator 返回 n 次投掷后所有合法序列数量，对 10^9+7 取模。
// rollMax[j] 表示面 j 最多连续出现的次数。
// Python 用大整数最后取模，这里对每步取模，模运算下结果一致。
func dieSimulator(n int, rollMax []int) int {
    const mod = 1000000007
    K := 0 // 骰子最大点数
    for _, v := range rollMax {
        if v > K {
            K = v
        }
    }

    // dp[i][j][k]：第 i 次投掷（0 起）后，最后一面为 j、该面连续出现 k+1 次的序列数
    dp := make([][][]int, n)
    for i := 0; i < n; i++ {
        dp[i] = make([][]int, 6)
        for j := 0; j < 6; j++ {
            dp[i][j] = make([]int, K)
        }
    }

    // 初始化基础状态：第一次投掷每个面出现一次的情况各有一种
    for j := 0; j < 6; j++ {
        dp[0][j][0] = 1
    }

    // 动态规划填表过程
    for i := 1; i < n; i++ {
        for j := 0; j < 6; j++ {
            // 上一次投掷为不同面：连续次数为 0
            s := 0
            for t := 0; t < 6; t++ {
                if t == j {
                    continue
                }
                for k := 0; k < rollMax[t]; k++ {
                    s = (s + dp[i-1][t][k]) % mod
                }
            }
            dp[i][j][0] = (dp[i][j][0] + s) % mod

            // 上一次投掷为相同面：连续次数 +1
            for k := 1; k < rollMax[j]; k++ {
                dp[i][j][k] = dp[i-1][j][k-1] % mod
            }
        }
    }

    // 结果计算：所有可能组合数量求和对 10^9 + 7 取模
    res := 0
    for j := 0; j < 6; j++ {
        for k := 0; k < K; k++ {
            res = (res + dp[n-1][j][k]) % mod
        }
    }
    return res
}
