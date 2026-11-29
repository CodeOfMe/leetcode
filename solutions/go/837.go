// 837. New 21 Game
package sol

func new21Game(n int, k int, w int) float64 {
    // K 为 0 或 N >= K+W 时必赢
    if k == 0 || n >= k+w {
        return 1.0
    }
    dp := make([]float64, n+1)
    dp[0] = 1.0
    Wsum, res := 1.0, 0.0
    for i := 1; i <= n; i++ {
        dp[i] += Wsum / float64(w) // 窗口内概率和 / W
        if i < k {
            Wsum += dp[i] // 还能继续抽牌
        } else {
            res += dp[i] // 已在 [K,N]，计入胜利概率
        }
        if i-w >= 0 {
            Wsum -= dp[i-w] // 维护滑动窗口
        }
    }
    return res
}
