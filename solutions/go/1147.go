// 1147. Longest Chunked Palindrome Decomposition
package sol

func longestDecomposition(S string) int {
    res := 0
    l, r := "", "" // 左右子串
    n := len(S)
    for i := 0; i < n; i++ {
        l += string(S[i])            // l += i
        r = string(S[n-1-i]) + r     // r = j + r（j 来自 reversed(S)）
        if l == r {                  // 找到回文分割点
            res++
            l, r = "", "" // 清空，准备下次比较
        }
    }
    return res
}
