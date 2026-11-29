// 187. Repeated DNA Sequences
package sol

// 滑动窗口统计每个长度 10 子串的出现次数，返回出现超过一次的
func findRepeatedDnaSequences(s string) []string {
    cnt := map[string]int{}
    res := []string{}
    for i := 0; i+10 <= len(s); i++ {
        sub := s[i : i+10]
        cnt[sub]++
        if cnt[sub] == 2 { // 恰好第二次时加入，天然去重
            res = append(res, sub)
        }
    }
    return res
}
