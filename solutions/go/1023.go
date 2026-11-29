// 1023. Camelcase Matching
package sol

// camelMatch 双指针：query 字符依次去匹配 pattern。
// 匹配上就前进；没匹配上但是大写字母说明多了一个大写，标记为不可能。
func camelMatch(queries []string, pattern string) []bool {
    res := make([]bool, len(queries))
    plen := len(pattern)
    for i, w := range queries {
        j := 0
        for k := 0; k < len(w); k++ {
            c := w[k]
            if j < plen && c == pattern[j] {
                j++
            } else if c >= 'A' && c <= 'Z' {
                // 多余的大写字母，永不匹配
                j = plen + 1
            }
        }
        res[i] = j == plen
    }
    return res
}
