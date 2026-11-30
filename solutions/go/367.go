// 367. Valid Perfect Square
package sol

// 从 1 开始逐步增大 i，直到 i*i 超过 num。
// 用 int64 计算 i*i 避免 int 溢出。
func isPerfectSquare(num int) bool {
    var i int64 = 1
    for i*i <= int64(num) {
        if i*i < int64(num) {
            i += 1
        } else if i*i == int64(num) {
            return true // 找到完全平方数
        }
    }
    return false // 循环结束仍未找到
}
