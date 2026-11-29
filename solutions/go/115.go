// 115. Distinct Subsequences
package sol

// numDistinct 统计 s 的子序列中等于 t 的个数。dp[i] 表示 t[0..i] 当前匹配方案数。
func numDistinct(s string, t string) int {
    chars := map[byte]bool{}
    index := map[byte][]int{}
    for i := 0; i < len(t); i++ {
        chars[t[i]] = true
        index[t[i]] = append(index[t[i]], i)
    }
    dp := make([]int, len(t))
    for k := 0; k < len(s); k++ {
        c := s[k]
        if chars[c] {
            // 按索引升序更新 t 中所有等于 c 的位置
            for _, i := range index[c] {
                if i > 0 {
                    dp[i] += dp[i-1]
                } else {
                    dp[i] += 1
                }
            }
        }
    }
    if len(t) == 0 {
        return 0
    }
    return dp[len(t)-1]
}
