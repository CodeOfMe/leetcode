// 673. Number of Longest Increasing Subsequence
package sol

import "sort"

// dp[j] = {以 j 结尾的 LIS 长度, 该长度的数量}
func findNumberOfLIS(nums []int) int {
    n := len(nums)
    if n == 0 {
        return 0
    }
    dp := make([][2]int, n)
    for i := range dp {
        dp[i] = [2]int{1, 1}
    }
    for i := 0; i < n-1; i++ {
        for j := i + 1; j < n; j++ {
            if nums[j] > nums[i] {
                if dp[i][0] >= dp[j][0] {
                    dp[j][0] = dp[i][0] + 1
                    dp[j][1] = dp[i][1]
                } else if dp[i][0] == dp[j][0]-1 {
                    dp[j][1] += dp[i][1]
                }
            }
        }
    }
    // 排序后统计最长长度的数量之和
    sort.Slice(dp, func(a, b int) bool {
        if dp[a][0] != dp[b][0] {
            return dp[a][0] < dp[b][0]
        }
        return dp[a][1] < dp[b][1]
    })
    maxLen := dp[n-1][0]
    total := 0
    for _, d := range dp {
        if d[0] == maxLen {
            total += d[1]
        }
    }
    return total
}
