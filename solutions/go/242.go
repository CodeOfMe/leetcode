// 242. Valid Anagram
package sol

import "sort"

func isAnagram(s string, t string) bool {
    // 直接比较排序后的字符串是否相等
    sb, tb := []byte(s), []byte(t)
    sort.Slice(sb, func(i, j int) bool { return sb[i] < sb[j] })
    sort.Slice(tb, func(i, j int) bool { return tb[i] < tb[j] })
    return string(sb) == string(tb)
}
