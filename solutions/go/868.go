// 868. Binary Gap
package sol

// 计算二进制表示中相邻两个 1 之间的最大距离（按 MSB 优先遍历，与 Python bin 一致）
func binaryGap(N int) int {
    bits := 0
    for t := N; t > 0; t >>= 1 {
        bits++ // N 的二进制位数
    }
    pre, dist := 0, 0
    for i := 0; i < bits; i++ {
        bit := (N >> uint(bits-1-i)) & 1 // 最高位起第 i 位
        if bit == 1 {
            if i-pre > dist {
                dist = i - pre
            }
            pre = i
        }
    }
    return dist
}
