// 14. Longest Common Prefix
package sol

// 逐列比较：只要所有串在 j 位置存在且字符相同，前缀长度 j 就 +1
func longestCommonPrefix(strs []string) string {
    j := 0
    n := len(strs)
    for n > 0 {
        ok := true
        for i := 1; i < n; i++ {
            if len(strs[i]) <= j || strs[i][j] != strs[i-1][j] {
                ok = false
                break
            }
        }
        if !ok || len(strs[0]) <= j {
            break
        }
        j++
    }
    if j == 0 {
        return ""
    }
    return strs[0][:j]
}
