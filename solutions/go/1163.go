// 1163. Last Substring in Lexicographical Order
package sol

func lastSubstring(s string) string {
    // 忠实还原 Python：对所有后缀取字典序最大者。
    // 最大后缀首字符必为全局最大字符，只在等于该字符处比较。
    maxc := s[0]
    for i := 1; i < len(s); i++ {
        if s[i] > maxc {
            maxc = s[i]
        }
    }
    best := 0
    for i := 1; i < len(s); i++ {
        if s[i] == maxc && s[i:] > s[best:] {
            best = i
        }
    }
    return s[best:]
}
