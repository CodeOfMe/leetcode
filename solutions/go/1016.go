// 1016. Binary String With Substrings Representing 1 To N
package sol

// queryString 收集 S 所有子串的二进制值（落在 [1,N] 内），再检查 1..N 是否全部出现。
// 子串值随延长单调增，超过 N 即停止，与 Python 的集合差集思路等价。
func queryString(S string, N int) bool {
    L := len(S)
    seen := map[int]bool{}
    for i := 0; i < L; i++ {
        v := 0
        for j := i; j < L; j++ {
            v = v*2 + int(S[j]-'0')
            if v > N {
                break
            }
            if v >= 1 {
                seen[v] = true
            }
        }
    }
    for t := 1; t <= N; t++ {
        if !seen[t] {
            return false
        }
    }
    return true
}
