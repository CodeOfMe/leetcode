// 859. Buddy Strings
package sol

// 判断能否交换 s 中的两个字符使 s 与 goal 相同
func buddyStrings(s string, goal string) bool {
    if len(s) != len(goal) {
        return false // 长度不等
    }
    type pair struct{ a, b byte }
    var diff []pair
    seen := map[byte]bool{}
    hasDuplicate := false // s 中是否有重复字符
    for i := 0; i < len(s); i++ {
        c := s[i]
        if seen[c] {
            hasDuplicate = true
        }
        seen[c] = true
        if s[i] != goal[i] {
            diff = append(diff, pair{s[i], goal[i]})
        }
    }
    // 恰两处不同且可互换，或完全相同且有重复字符
    if len(diff) == 2 {
        return diff[0].a == diff[1].b && diff[0].b == diff[1].a
    }
    if len(diff) == 0 {
        return hasDuplicate
    }
    return false
}
