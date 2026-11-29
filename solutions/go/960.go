// 960. Delete Columns to Make Sorted III
package sol

func minDeletionSize960(A []string) int {
    m := len(A)
    n := len(A[0])
    dp := make([]int, n)
    for i := range dp {
        dp[i] = 1 // 每列至少保留 1
    }
    // 求可保留列的最长递增子序列（列间逐行非降）
    for j := 1; j < n; j++ {
        for i := 0; i < j; i++ {
            ok := true
            for k := 0; k < m; k++ {
                if A[k][i] > A[k][j] {
                    ok = false
                    break
                }
            }
            if ok && dp[i]+1 > dp[j] {
                dp[j] = dp[i] + 1
            }
        }
    }
    mx := 0
    for _, v := range dp {
        if v > mx {
            mx = v
        }
    }
    return n - mx
}
