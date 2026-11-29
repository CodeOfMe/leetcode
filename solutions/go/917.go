// 917. Reverse Only Letters
package sol

import "strings"

func reverseOnlyLetters(s string) string {
    // 先筛出所有字母，再遍历原串，字母位置倒序回填
    letters := strings.Map(func(r rune) rune {
        if (r >= 'a' && r <= 'z') || (r >= 'A' && r <= 'Z') {
            return r
        }
        return -1
    }, s)
    b := []byte(s)
    p := len(letters) - 1
    for i := 0; i < len(b); i++ {
        c := b[i]
        if (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') {
            b[i] = letters[p]
            p--
        }
    }
    return string(b)
}
