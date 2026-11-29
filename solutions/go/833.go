// 833. Find And Replace in String
package sol

import (
    "strings"
)

type pair struct{ src, tgt string }

func findReplaceString(s string, indices []int, sources []string, targets []string) string {
    // dic: 起始位置 -> (源串, 目标串)
    dic := map[int]pair{}
    for i := range sources {
        pos := indices[i]
        if pos < len(s) && strings.HasPrefix(s[pos:], sources[i]) {
            dic[pos] = pair{sources[i], targets[i]}
        }
    }
    var res strings.Builder
    j := 0
    for j < len(s) {
        if p, ok := dic[j]; ok {
            res.WriteString(p.tgt)            // 拼接目标串
            j += len(p.src)                   // 跳过源串
        } else {
            res.WriteByte(s[j])
            j++
        }
    }
    return res.String()
}
