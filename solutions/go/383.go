// 383. Ransom Note
package sol

// 统计 magazine 中每个字符的次数，逐个消耗 ransomNote 所需字符
func canConstruct(ransomNote string, magazine string) bool {
    var cnt [256]int
    for i := 0; i < len(magazine); i++ {
        cnt[magazine[i]]++
    }
    for i := 0; i < len(ransomNote); i++ {
        if cnt[ransomNote[i]] > 0 {
            cnt[ransomNote[i]]--
        } else {
            return false
        }
    }
    return true
}
