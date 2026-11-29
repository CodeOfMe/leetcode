// 520. Detect Capital
package sol

import "unicode"

// 检查单词的大写使用是否正确：首字母大写且其余全小写，或全大写，或全小写。
func detectCapitalUse(word string) bool {
    allUpper, allLower := true, true
    for _, r := range word {
        if !unicode.IsUpper(r) {
            allUpper = false
        }
        if !unicode.IsLower(r) {
            allLower = false
        }
    }
    // 首字母大写且其余全小写
    runes := []rune(word)
    firstUpperRestLower := unicode.IsUpper(runes[0])
    for i := 1; i < len(runes); i++ {
        if !unicode.IsLower(runes[i]) {
            firstUpperRestLower = false
            break
        }
    }
    return firstUpperRestLower || allUpper || allLower
}
