// 76. Minimum Window Substring
package sol

// 忠实还原 Python 思路：先扩张右端直到覆盖 t 的全部不同字符，
// 再滑动窗口收缩左端，记录最小覆盖子串。
func minWindow(s string, t string) string {
    cntS := map[byte]int{}
    cntT := map[byte]int{}
    n := len(s)
    for i := 0; i < len(t); i++ {
        cntT[t[i]]++
    }
    distinct := len(cntT)
    left, r := 0, -1
    L, l := 0, 0
    // 扩张右端直到覆盖 t 的全部不同字符
    for left < distinct {
        r++
        if r >= n {
            return ""
        }
        cntS[s[r]]++
        if _, ok := cntT[s[r]]; ok && cntS[s[r]] == cntT[s[r]] {
            left++
        }
    }
    R := r
    cntS[s[r]]--
    // 滑动窗口寻找最小覆盖子串的右边界
    for l < r && r < n {
        cntS[s[r]]++
        for {
            need, ok := cntT[s[l]]
            if ok && cntS[s[l]] <= need {
                break
            }
            cntS[s[l]]--
            l++
        }
        if r-l < R-L {
            L, R = l, r
        }
        r++
    }
    return s[L : R+1]
}
