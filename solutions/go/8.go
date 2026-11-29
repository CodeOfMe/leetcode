// 8. String to Integer (atoi)
package sol

// 去掉前导空白，匹配可选符号后的连续数字，按 32 位范围截断
func myAtoi(s string) int {
    i := 0
    for i < len(s) && (s[i] == ' ' || s[i] == '\t' || s[i] == '\n' ||
        s[i] == '\r' || s[i] == '\v' || s[i] == '\f') {
        i++
    }
    sign := 1
    if i < len(s) && (s[i] == '+' || s[i] == '-') {
        if s[i] == '-' {
            sign = -1
        }
        i++
    }
    val := 0
    for i < len(s) && s[i] >= '0' && s[i] <= '9' {
        val = val*10 + int(s[i]-'0')
        if sign == 1 && val > 2147483647 {
            return 2147483647
        }
        if sign == -1 && -val < -2147483648 {
            return -2147483648
        }
        i++
    }
    return sign * val
}
