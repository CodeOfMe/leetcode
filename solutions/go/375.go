// 375. Guess Number Higher or Lower II
package sol

// 区间 DP，等价于 Python 的记忆化 dfs(1, n)
func getMoneyAmount(n int) int {
    dp := make([][]int, n+2)
    for i := range dp {
        dp[i] = make([]int, n+2)
    }
    for length := 2; length <= n; length++ {
        for l := 1; l+length-1 <= n; l++ {
            r := l + length - 1
            best := 1 << 60
            // 枚举猜测值，区间与 Python 的 range(l, r) 对齐（不含 r）
            for num := l; num < r; num++ {
                cost := num + max(dp[l][num-1], dp[num+1][r])
                if cost < best {
                    best = cost
                }
            }
            dp[l][r] = best
        }
    }
    return dp[1][n]
}

func max(a, b int) int {
    if a > b {
        return a
    }
    return b
}
