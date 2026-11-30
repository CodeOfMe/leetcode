// 233. Number of Digit One
package sol

// 逐位统计 1 出现的次数
func countDigitOne(n int) int {
    if n <= 0 {
        return 0 // 输入小于等于 0 直接返回 0
    }
    q, x, ans := n, 1, 0
    for q > 0 {
        digit := q % 10 // 当前位的数字
        q /= 10         // 去掉末尾数字

        ans += q * x // 低位贡献

        if digit == 1 {
            ans += n%x + 1 // 当前位为 1
        } else if digit > 1 {
            ans += x // 当前位大于 1
        }

        x *= 10 // 进到下一位
    }
    return ans
}
