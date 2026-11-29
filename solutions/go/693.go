// 693. Binary Number with Alternating Bits
package sol

// n ^ (n>>1) 全为 1 时即为交替位
func hasAlternatingBits(n int) bool {
    x := n ^ (n >> 1)
    return x&(x+1) == 0
}
