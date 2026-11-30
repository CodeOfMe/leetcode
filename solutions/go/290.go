// 290. Word Pattern
package sol

import "strings"

func wordPattern(pattern string, s string) bool {
    // 按空格切分出单词
    words := strings.Fields(s)

    // 单词数与模式长度必须相等
    if len(words) != len(pattern) {
        return false
    }

    // 维护 word -> pattern 字符 的双射映射
    dic := map[string]byte{}
    for i, word := range words {
        p0 := pattern[i]
        valUsed := false
        for _, v := range dic {
            if v == p0 {
                valUsed = true
                break
            }
        }
        mapped, ok := dic[word]
        if !valUsed && !ok {
            dic[word] = p0
        } else {
            if !ok || mapped != p0 {
                return false
            }
        }
    }
    return true
}
