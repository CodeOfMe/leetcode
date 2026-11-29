// 761. Special Binary String
package sol

import "sort"
import "strings"

// 特殊串递归构造：扫描 s，count 归零处切出一个 "1...0" 子串，
// 递归处理其内部，得到 '1' + 内部最大值 + '0'；最后升序排序再反转拼接。
func makeLargestSpecial(s string) string {
    var res []string
    count, i := 0, 0
    for j := 0; j < len(s); j++ {
        if s[j] == '1' {
            count++
        } else {
            count--
        }
        if count == 0 {
            res = append(res, "1"+makeLargestSpecial(s[i+1:j])+"0")
            i = j + 1
        }
    }
    // 升序排序后反转（即降序）拼接，得到最大值
    sort.Strings(res)
    var b strings.Builder
    for k := len(res) - 1; k >= 0; k-- {
        b.WriteString(res[k])
    }
    return b.String()
}
