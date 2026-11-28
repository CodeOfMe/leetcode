// 377. Combination Sum IV
package sol

// 组合总数：dp[s] 表示和为 s 的组合数（考虑顺序），等价于 Python 的记忆化 dfs(0)
func combinationSum4(nums []int, target int) int {
    dp := make([]uint32, target+1)
    dp[0] = 1
    for s := 1; s <= target; s++ {
        var cnt uint32
        for _, num := range nums {
            if num <= s {
                cnt += dp[s-num]
            }
        }
        dp[s] = cnt
    }
    return int(dp[target])
}
