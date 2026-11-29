// 1221. Split a String in Balanced Strings
package sol

// balancedStringSplit 统计平衡子串的数量
func balancedStringSplit(s string) int {
    res, cnt := 0, 0
    // 遍历输入字符串 s 中的每一个字符 c
    for _, ch := range s {
        if ch == 'L' {
            cnt += 1 // L 让平衡计数器 +1
        } else if ch == 'R' {
            cnt -= 1 // R 让平衡计数器 -1
        }
        if cnt == 0 {
            res += 1 // 计数归零说明找到一个平衡子串
        }
    }
    return res
}
