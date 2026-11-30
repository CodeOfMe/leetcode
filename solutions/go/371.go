// 371. Sum of Two Integers
package sol

// 用异或求不进位和、与后左移求进位，循环直到进位为 0。
// 用 uint32 模拟固定 32 位位宽，避免溢出问题。
func getSum(a int, b int) int {
    ua := uint32(a)
    ub := uint32(b)
    for ub != 0 {
        carry := (ua & ub) << 1 // 进位部分
        ua = ua ^ ub            // 不进位部分
        ub = carry
    }
    return int(int32(ua)) // 按补码解释回 int
}
