// 819. Most Common Word
package sol

import "strings"

// 用正则 \w+ 提取单词（字母/数字），转小写后统计非禁用词的最高频词
func mostCommonWord(paragraph string, banned []string) string {
    bannedSet := map[string]bool{}
    for _, b := range banned {
        bannedSet[b] = true
    }
    isWord := func(c byte) bool {
        return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9')
    }
    dic := map[string]int{}
    mx0 := 0
    mx1 := ""
    i := 0
    for i < len(paragraph) {
        if !isWord(paragraph[i]) {
            i++
            continue
        }
        var sb strings.Builder
        for i < len(paragraph) && isWord(paragraph[i]) {
            c := paragraph[i]
            if c >= 'A' && c <= 'Z' {
                c = c - 'A' + 'a'
            }
            sb.WriteByte(c)
            i++
        }
        w := sb.String()
        if bannedSet[w] {
            continue
        }
        dic[w]++
        if dic[w] > mx0 {
            mx0 = dic[w]
        }
        if mx0 == dic[w] {
            mx1 = w
        }
    }
    return mx1
}
