// 937. Reorder Log Files
package sol

import (
    "sort"
    "strings"
)

func reorderLogFiles(logs []string) []string {
    var letter, digit []string
    for _, l := range logs {
        sp := strings.IndexByte(l, ' ')
        c := l[sp+1]
        if (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') {
            letter = append(letter, l)
        } else {
            digit = append(digit, l)
        }
    }
    // 按 (空格后的内容, 标识符) 排序，对应 Python 的 key=(x[sp:], x[:sp])
    sort.SliceStable(letter, func(i, j int) bool {
        x, y := letter[i], letter[j]
        sx := strings.IndexByte(x, ' ')
        sy := strings.IndexByte(y, ' ')
        kx, ky := x[sx:], y[sy:]
        if kx != ky {
            return kx < ky
        }
        return x[:sx] < y[:sy]
    })
    return append(letter, digit...)
}
