// 44. Wildcard Matching
package sol

func isMatch(s string, p string) bool {
    // 贪心双指针 + 星号回溯。'?' 匹配单个字符，'*' 匹配任意长度子串。
    sp, pp, match := 0, 0, 0
    star := -1 // 记录最近一个 '*' 的位置
    for sp < len(s) {
        if pp < len(p) && (s[sp] == p[pp] || p[pp] == '?') {
            sp++
            pp++
        } else if pp < len(p) && p[pp] == '*' {
            star = pp
            match = sp
            pp++
        } else if star != -1 {
            pp = star + 1
            match++
            sp = match
        } else {
            return false
        }
    }
    for pp < len(p) && p[pp] == '*' {
        pp++
    }
    return pp == len(p)
}
