// 953. Verifying an Alien Dictionary
package sol

func isAlienSorted(words []string, order string) bool {
    ind := map[byte]int{} // 字符 -> 外星字母表次序
    for i := 0; i < len(order); i++ {
        ind[order[i]] = i
    }
    for w := 0; w+1 < len(words); w++ {
        a, b := words[w], words[w+1]
        // 较短单词是较长单词前缀时，顺序错误
        if len(a) > len(b) && a[:len(b)] == b {
            return false
        }
        for k := 0; k < len(a) && k < len(b); k++ {
            if ind[a[k]] < ind[b[k]] {
                break // 找到正确顺序
            } else if ind[a[k]] > ind[b[k]] {
                return false
            }
        }
    }
    return true
}
