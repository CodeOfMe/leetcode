// 500. Keyboard Row
package sol

import "strings"

func findWords(words []string) []string {
    // 三行字符串集合，判定单词小写后是否全落同一行。
    rows := []string{"qwertyuiop", "asdfghjkl", "zxcvbnm"}
    res := []string{}
    for _, w := range words {
        low := strings.ToLower(w)
        for _, row := range rows {
            ok := true
            for _, c := range low {
                if !strings.ContainsRune(row, c) {
                    ok = false
                    break
                }
            }
            if ok {
                res = append(res, w)
                break
            }
        }
    }
    return res
}
