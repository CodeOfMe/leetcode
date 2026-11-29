// 168. Excel Sheet Column Title
package sol

// convertToTitle 将整数 n 转换为对应的 Excel 列标题（1->A, 26->Z, 27->AA ...）
func convertToTitle(n int) string {
    var result []byte
    // 当 n 大于 0 时持续转换
    for n > 0 {
        if n%26 == 0 {
            // n 模 26 等于 0，当前位为 'Z'
            result = append(result, 'Z')
            n = n/26 - 1
        } else {
            // 否则计算当前字符
            result = append(result, byte((n%26)+int('A')-1))
            n = n / 26
        }
    }
    // 反转得到正确列标题
    for i, j := 0, len(result)-1; i < j; i, j = i+1, j-1 {
        result[i], result[j] = result[j], result[i]
    }
    return string(result)
}
