// 368. Largest Divisible Subset
package sol

import "sort"

// dp[i] 保存以 nums[i] 结尾的最大可整除子集（nums 已升序排序）。
// 双重循环枚举 i<j，若 dp[j] 末尾能被 dp[i] 末尾整除且 dp[i] 更长，则接上 dp[j] 末尾。
func largestDivisibleSubset(nums []int) []int {
    sort.Ints(nums)
    n := len(nums)
    dp := make([][]int, n)
    for i := 0; i < n; i++ {
        dp[i] = []int{nums[i]}
    }

    for i := 0; i < n-1; i++ {
        for j := i + 1; j < n; j++ {
            if dp[j][len(dp[j])-1]%dp[i][len(dp[i])-1] == 0 && len(dp[i]) >= len(dp[j]) {
                nxt := append(append([]int{}, dp[i]...), dp[j][len(dp[j])-1])
                dp[j] = nxt
            }
        }
    }

    if len(dp) == 0 {
        return []int{}
    }
    // 取最长的子集（Python 用稳定排序按长度取最后一个）
    best := 0
    for i := 1; i < n; i++ {
        if len(dp[i]) > len(dp[best]) {
            best = i
        }
    }
    return dp[best]
}
