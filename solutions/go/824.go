// 824. Goat Latin
package sol

import "strings"

func isVowel824(c byte) bool {
    switch c {
    case 'a', 'e', 'i', 'o', 'u', 'A', 'E', 'I', 'O', 'U':
        return true
    }
    return false
}

// 按空格分词：元音开头保留原词，辅音开头把首字母移到末尾；再加 "ma" 再加 (i+2) 个 'a'，空格连接。
func toGoatLatin824(S string) string {
    words := strings.Fields(S)
    parts := make([]string, 0, len(words))
    for i, w := range words {
        var t string
        if isVowel824(w[0]) {
            t = w
        } else {
            t = w[1:] + w[:1]
        }
        t += "ma" + strings.Repeat("a", i+2)
        parts = append(parts, t)
    }
    return strings.Join(parts, " ")
}
