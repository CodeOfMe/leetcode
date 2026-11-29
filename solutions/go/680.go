// 680. Valid Palindrome II
package sol

// 双指针向内收缩，遇到不等时尝试删左或删右（各走一次纯回文判断）
func validPalindrome(s string) bool {
    return dfs(s, 0, len(s)-1, 0)
}

func dfs(s string, l, r, cnt int) bool {
    for l < r && s[l] == s[r] {
        l++
        r--
    }
    if l >= r {
        return true
    }
    if cnt > 0 {
        return false
    }
    return dfs(s, l+1, r, 1) || dfs(s, l, r-1, 1)
}
