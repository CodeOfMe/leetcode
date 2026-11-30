// 338. Counting Bits
package sol

// 计算 0 到 num 之间每个数的二进制表示中 1 的个数
func countBits338(n int) []int {
    res := make([]int, n+1)
    for i := 0; i <= n; i++ {
        cnt, x := 0, i
        for x > 0 {
            cnt += x & 1 // 统计二进制中 1 的个数
            x >>= 1
        }
        res[i] = cnt
    }
    return res
}
