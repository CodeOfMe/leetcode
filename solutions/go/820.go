// 820. Short Encoding of Words
package sol

// 用集合去重，再删除每个单词的所有非空真后缀，最后求剩余单词长度+1 之和。
func minimumLengthEncoding(words []string) int {
    s := map[string]bool{}
    for _, w := range words {
        s[w] = true
    }
    for _, word := range words {
        for i := 1; i < len(word); i++ {
            delete(s, word[i:])
        }
    }
    res := 0
    for w := range s {
        res += len(w) + 1
    }
    return res
}
