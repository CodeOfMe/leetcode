// 387. First Unique Character in a String
package sol

// 统计每个字符出现次数，第二次遍历找第一个计数为 1 的索引
func firstUniqChar(s string) int {
    var cnt [256]int
    for i := 0; i < len(s); i++ {
        cnt[s[i]]++
    }
    for i := 0; i < len(s); i++ {
        if cnt[s[i]] == 1 {
            return i
        }
    }
    return -1
}
