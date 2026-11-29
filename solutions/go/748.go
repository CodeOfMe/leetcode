// 748. Shortest Completing Word
package sol

// 统计 licensePlate 的小写字母频率（过滤非字母），遍历 words 找最短的、字母频率足以覆盖的词。
func shortestCompletingWord(licensePlate string, words []string) string {
    need := [26]int{}
    for _, c := range licensePlate {
        if c >= 'a' && c <= 'z' {
            need[c-'a']++
        } else if c >= 'A' && c <= 'Z' {
            need[c-'A']++
        }
    }

    best := ""
    bestLen := 1 << 30
    for _, word := range words {
        cnt := [26]int{}
        for _, c := range word {
            if c >= 'a' && c <= 'z' {
                cnt[c-'a']++
            } else if c >= 'A' && c <= 'Z' {
                cnt[c-'A']++
            }
        }
        // 判断 cnt 是否覆盖 need 中所有字母且数量足够
        ok := true
        for i := 0; i < 26; i++ {
            if need[i] > cnt[i] {
                ok = false
                break
            }
        }
        if ok && len(word) < bestLen {
            best, bestLen = word, len(word)
        }
    }
    return best
}
