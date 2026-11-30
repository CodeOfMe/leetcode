// 884. Uncommon Words from Two Sentences
package sol

import "strings"

func uncommonFromSentences(s1 string, s2 string) []string {
    // 统计每句的词频
    c1 := map[string]int{}
    c2 := map[string]int{}
    for _, w := range strings.Fields(s1) {
        c1[w]++
    }
    for _, w := range strings.Fields(s2) {
        c2[w]++
    }

    res := []string{}
    // 只在 s1 出现一次且不在 s2
    for w, c := range c1 {
        if c == 1 {
            if _, ok := c2[w]; !ok {
                res = append(res, w)
            }
        }
    }
    // 只在 s2 出现一次且不在 s1
    for w, c := range c2 {
        if c == 1 {
            if _, ok := c1[w]; !ok {
                res = append(res, w)
            }
        }
    }
    return res
}
