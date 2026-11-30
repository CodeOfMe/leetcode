// 903. Valid Permutations for DI Sequence
package sol

// dp[j] 表示满足前缀约束、且当前末尾排第 j 小的排列数。
// 遇到 'I' 递增：去掉末尾，前缀和从左往右累加。
// 遇到 'D' 递减：去掉开头，后缀和从右往左累加。
// 中间累加对 1e9+7 取模（与 Python 末尾取模结果一致，避免溢出）。
func numPermsDISequence(s string) int {
    const MOD = 1000000007
    n := len(s)
    dp := make([]int, n+1)
    for i := range dp {
        dp[i] = 1
    }
    length := n + 1

    for _, c := range s {
        if c == 'I' {
            // 处理递增序列：dp = dp[:-1]
            length--
            for i := 1; i < length; i++ {
                dp[i] = (dp[i] + dp[i-1]) % MOD
            }
        } else {
            // 处理递减序列：dp = dp[1:]
            for i := 0; i+1 < length; i++ {
                dp[i] = dp[i+1]
            }
            length--
            for i := length - 2; i >= 0; i-- {
                dp[i] = (dp[i] + dp[i+1]) % MOD
            }
        }
    }
    return dp[0] % MOD
}
