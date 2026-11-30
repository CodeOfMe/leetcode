// 446. Arithmetic Slices II - Subsequence
package sol

// dp[j] 记录以 j 结尾、差值为 diff 的弱等差子序列个数
func numberOfArithmeticSlices(A []int) int {
    n := len(A)
    dp := make([]map[int]int, n)
    for i := range dp {
        dp[i] = map[int]int{}
    }
    res := 0
    for j := 0; j < n; j++ {
        for i := 0; i < j; i++ {
            diff := A[j] - A[i]
            if v, ok := dp[i][diff]; ok {
                dp[j][diff] += v
            } else {
                dp[j][diff] += 1 // 对应 dp[i].get(diff, 1)
            }
            if c, ok := dp[i][diff]; ok {
                res += c
                dp[j][diff] += 1
            }
        }
    }
    return res
}
