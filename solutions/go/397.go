// 397. Integer Replacement
package sol

// integerReplacement 输入整数 n，返回把它变成 1 所需的最少操作次数。
// 每次操作可以是：偶数时除以 2；奇数时加 1 或减 1。
//   - n 等于 1 时无需操作，返回 0。
//   - n 为偶数时递归处理 n/2，结果加 1。
//   - n 为奇数时分别尝试 n+1 与 n-1，取较小值再加 1。
//
// n = 2^31 - 1 时 n+1 会溢出 32 位（Python 是任意精度整数），内部用 int64。
func integerReplacement(n int) int {
    return helper(int64(n))
}

func helper(n int64) int {
    if n == 1 {
        return 0
    }
    if n%2 == 0 {
        return helper(n / 2) + 1
    }
    a, b := helper(n+1), helper(n-1)
    if a < b {
        return a + 1
    }
    return b + 1
}
