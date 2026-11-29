// 1218. Longest Arithmetic Subsequence of Given Difference
package sol

// dp[x] 记录以值 x 结尾的最长等差子序列长度
func longestSubsequence(arr []int, d int) int {
    dp := map[int]int{}
    res := 0
    for _, a := range arr {
        v := dp[a]
        if c := dp[a-d] + 1; c > v {
            v = c
        }
        dp[a] = v
        if v > res {
            res = v
        }
    }
    return res
}
