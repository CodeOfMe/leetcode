// 521. Longest Uncommon Subsequence I
package sol

// 若两串相等则不存在非公共子序列，返回 -1；否则返回两串长度的较大者。
func findLUSlength(a string, b string) int {
    if a == b {
        return -1
    }
    if len(a) > len(b) {
        return len(a)
    }
    return len(b)
}
