// 693. Binary Number with Alternating Bits
package sol

func hasAlternatingBits(n int) bool {
	// n ^ (n>>1) 应全为 1；全 1 时加 1 进位后为 0
	x := n ^ (n >> 1)
	return x&(x+1) == 0
}
