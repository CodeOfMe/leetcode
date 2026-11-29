// 179. Largest Number
package sol

import (
    "sort"
    "strconv"
    "strings"
)

// 转成字符串后按 "a+b" 与 "b+a" 的字典序排序（降序拼接），最后去前导零
func largestNumber(nums []int) string {
    s := make([]string, len(nums))
    for i, x := range nums {
        s[i] = strconv.Itoa(x)
    }
    sort.Slice(s, func(i, j int) bool {
        return s[i]+s[j] > s[j]+s[i]
    })
    res := strings.Join(s, "")
    // 去掉前导零（全零时保留一个 "0"）
    p := 0
    for p+1 < len(res) && res[p] == '0' {
        p++
    }
    return res[p:]
}
