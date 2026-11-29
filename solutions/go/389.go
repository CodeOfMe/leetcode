// 389. Find the Difference
package sol

// 统计 t 与 s 的字符计数差，多出来的那个字符计数为 1
func findTheDifference(s string, t string) byte {
    var cnt [256]int
    for i := 0; i < len(t); i++ {
        cnt[t[i]]++
    }
    for i := 0; i < len(s); i++ {
        cnt[s[i]]--
    }
    for i := 0; i < 256; i++ {
        if cnt[i] > 0 {
            return byte(i)
        }
    }
    return 0
}
