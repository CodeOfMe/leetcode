// 171. Excel Sheet Column Number
package sol

// titleToNumber 将 Excel 列标题转换为对应数字：'A'->1, 'Z'->26, 'AA'->27 ...
// 正向遍历 res = res*26 + (char-'A'+1)，等价于 Python 按权重累加。
func titleToNumber(s string) int {
    res := 0
    for i := 0; i < len(s); i++ {
        res = res*26 + int(s[i]) - int('A') + 1
    }
    return res
}
