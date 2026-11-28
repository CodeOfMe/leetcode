// 172. Factorial Trailing Zeroes
package sol

// 计算 n! 的末尾零个数，递归：n/5 + (n/5)! 的末尾零
func trailingZeroes(n int) int {
    if n == 0 {
        return 0
    }
    return n/5 + trailingZeroes(n/5)
}
