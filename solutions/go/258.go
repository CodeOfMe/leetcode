// 258. Add Digits
package sol

// 反复求各位数字之和，直到结果为一位数（等价于 Python 版的字符串循环求和）
func addDigits(num int) int {
    for num >= 10 {
        s := 0
        for num > 0 {
            s += num % 10
            num /= 10
        }
        num = s
    }
    return num
}
