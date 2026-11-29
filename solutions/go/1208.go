// 1208. Get Equal Substrings Within Budget
package sol

// 滑动窗口：在总花费不超过 mx 的前提下，求最长子串长度
func equalSubstring(s string, t string, mx int) int {
    n := len(s)
    i := 0
    j := 0
    for j = 0; j < n; j++ {
        mx -= abs(int(s[j]) - int(t[j]))
        if mx < 0 {
            // 预算不足，缩小左边界并恢复对应消耗
            mx += abs(int(s[i]) - int(t[i]))
            i++
        }
    }
    return j - i + 1
}

func abs(x int) int {
    if x < 0 {
        return -x
    }
    return x
}
